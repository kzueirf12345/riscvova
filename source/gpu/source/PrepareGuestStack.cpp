#include <gpu/GPU.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>
#include <vector>

#include <common/ErrorHandling.hpp>
#include <g_memory/GMemory.hpp>
#include <g_memory/GRegisters.hpp>

namespace rvv::execution {
namespace {

constexpr std::size_t G_WORD_SIZE = sizeof(std::uint32_t);

struct StackFrameSizes {
    std::size_t table_size;
    std::size_t frame_size;
};

static void
StoreWord(
    const std::span<std::byte> dest, const std::size_t offset, const std::uint32_t value
) noexcept
{
    for (std::size_t index = 0; index < G_WORD_SIZE; ++index)
    {
        dest[offset + index] = static_cast<std::byte>((value >> (index * 8)) & 0xffu);
    }
}

[[nodiscard]] static std::expected<StackFrameSizes, error::Error>
CalculateStackFrameSizes(
    const std::span<const std::string> g_argv, const std::size_t stack_size
) noexcept
{
    if (g_argv.size() > stack_size / G_WORD_SIZE - 2)
    {
        return std::unexpected(error::Error::GuestStackArgumentsTooLarge);
    }

    const auto table_size = (g_argv.size() + 2) * G_WORD_SIZE;
    auto frame_size = table_size;
    for (const auto& argument : g_argv)
    {
        if (argument.size() >= stack_size - frame_size)
        {
            return std::unexpected(error::Error::GuestStackArgumentsTooLarge);
        }
        frame_size += argument.size() + 1;
    }

    return StackFrameSizes{table_size, frame_size};
}

[[nodiscard]] static std::expected<config::GAddress, error::Error>
AlignStackPointer(
    const gmemory::GMemory::GStack& g_stack, const std::size_t frame_size
) noexcept
{
    const auto g_unaligned_sp = g_stack.Top() - static_cast<config::GAddress>(frame_size);
    const auto g_sp = g_unaligned_sp & ~(config::G_STACK_ALIGNMENT - 1);
    if (g_sp < g_stack.Bottom())
    {
        return std::unexpected(error::Error::GuestStackArgumentsTooLarge);
    }

    return g_sp;
}

[[nodiscard]] static std::expected<void, error::Error>
LoadStackFrame(
    const gmemory::GMemory::GStack& g_stack, const config::GAddress g_sp,
    const std::span<const std::string> g_argv, const StackFrameSizes sizes
) try
{
    std::vector<std::byte> frame(sizes.frame_size);
    StoreWord(frame, 0, static_cast<std::uint32_t>(g_argv.size()));

    auto string_offset = sizes.table_size;
    for (std::size_t index = 0; index < g_argv.size(); ++index)
    {
        const auto g_string = g_sp + static_cast<config::GAddress>(string_offset);
        StoreWord(frame, (index + 1) * G_WORD_SIZE, g_string);

        const auto& argument = g_argv[index];
        const auto size = argument.size() + 1;
        std::memcpy(frame.data() + string_offset, argument.c_str(), size);
        string_offset += size;
    }

    RVV_RETURN_IF_ERROR(g_stack.Write(g_sp, frame));
    return {};
}
catch (const std::bad_alloc&)
{
    return std::unexpected(error::Error::OutOfMemory);
}

} // namespace


std::expected<void, error::Error>
GPU::Prepare(const std::span<const std::string> g_argv)
{
    const auto g_stack = g_memory_.GetStack();
    const auto stack_size = std::size_t{g_stack.Top() - g_stack.Bottom()};

/*Desc

---table---
sp +  0   2                 argc
sp +  4   sp + 16           argv[0]
sp +  8   sp + 24           argv[1]
sp + 12   0                 argv[2]
---data---
sp + 16   "app.elf\0"       8 byte
sp + 24   "hi\0"            3 byte

*/

    RVV_ASSIGN_OR_RETURN(const auto sizes, CalculateStackFrameSizes(g_argv, stack_size));
    RVV_ASSIGN_OR_RETURN(const auto g_sp, AlignStackPointer(g_stack, sizes.frame_size));
    RVV_RETURN_IF_ERROR(LoadStackFrame(g_stack, g_sp, g_argv, sizes));

    return g_registers_.WriteInteger(config::G_STACK_POINTER_REGISTER_INDEX, g_sp);
}

} // namespace rvv::execution
