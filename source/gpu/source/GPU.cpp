#include <gpu/GPU.hpp>

#include <array>
#include <cstddef>

#include <g_memory/GMemory.hpp>
#include <g_memory/GRegisters.hpp>

namespace {

[[nodiscard]] constexpr rvv::config::InstructionRaw InstructionFromLSB(
    const std::array<std::byte, rvv::config::G_INSTRUCTION_SIZE>& bytes
) noexcept
{
    rvv::config::InstructionRaw g_instruction = 0;
    
    for (std::size_t byte_index = bytes.size(); byte_index > 0; --byte_index)
    {
        g_instruction = (g_instruction << 8)
            | std::to_integer<rvv::config::InstructionRaw>(bytes[byte_index - 1]);
    }

    return g_instruction;
}

} // namespace

namespace rvv::execution {

GPU::GPU(gmemory::GMemory& g_memory, gmemory::GRegisters& g_registers) noexcept
    : g_memory_(g_memory), g_registers_(g_registers)
{}

std::expected<void, error::Error> GPU::Run()
{
    const auto g_pc = g_registers_.GetPC();
    const auto g_instruction = FetchInstruction(g_pc);
    if (!g_instruction)
    {
        return std::unexpected(g_instruction.error());
    }

    // TODO: Decode and execute the instruction.
    return {};
}

std::expected<config::InstructionRaw, error::Error>
GPU::FetchInstruction(const config::GAddress g_pc) const
{
    if (g_pc % config::G_INSTRUCTION_SIZE != 0)
    {
        return std::unexpected(error::Error::GInstructionAddressInvalid);
    }

    std::array<std::byte, config::G_INSTRUCTION_SIZE> bytes{};
    const auto read = g_memory_.At(g_pc).Read(bytes);
    if (!read)
    {
        return std::unexpected(read.error());
    }

    return InstructionFromLSB(bytes);
}

} // namespace rvv::execution
