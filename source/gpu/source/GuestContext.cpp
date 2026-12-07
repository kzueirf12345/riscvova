#include <gpu/GuestContext.hpp>

#include <g_memory/GMemory.hpp>
#include <g_memory/GRegisters.hpp>

namespace rvv::execution {

GuestContext::GuestContext(
    gmemory::GRegisters& g_registers, gmemory::GMemory& g_memory
) noexcept
    : g_registers_(g_registers), g_memory_(g_memory)
{}

config::GAddress
GuestContext::GetPC() const noexcept
{
    return g_registers_.GetPC();
}

std::expected<config::GRegisterValue, error::Error>
GuestContext::ReadIntegerRegister(const std::size_t g_index) const noexcept
{
    return g_registers_.ReadInteger(g_index);
}

std::expected<void, error::Error>
GuestContext::WriteIntegerRegister(
    const std::size_t g_index, const config::GRegisterValue g_value
) noexcept
{
    return g_registers_.WriteInteger(g_index, g_value);
}

std::expected<config::GRegisterValue, error::Error>
GuestContext::ReadFloatRegister(const std::size_t g_index) const noexcept
{
    return g_registers_.ReadFloat(g_index);
}

std::expected<void, error::Error>
GuestContext::WriteFloatRegister(
    const std::size_t g_index, const config::GRegisterValue g_bits
) noexcept
{
    return g_registers_.WriteFloat(g_index, g_bits);
}

std::expected<config::GRegisterValue, error::Error>
GuestContext::ReadCSR(const std::uint32_t g_address) const noexcept
{
    return g_registers_.ReadCSR(g_address);
}

std::expected<void, error::Error>
GuestContext::WriteCSR(
    const std::uint32_t g_address, const config::GRegisterValue g_value
) noexcept
{
    return g_registers_.WriteCSR(g_address, g_value);
}

std::expected<void, error::Error>
GuestContext::ReadMemory(
    const config::GAddress g_address, const std::span<std::byte> destination
) const
{
    return g_memory_.At(g_address).Read(destination);
}

std::expected<void, error::Error>
GuestContext::WriteMemory(
    const config::GAddress g_address, const std::span<const std::byte> source
)
{
    return g_memory_.At(g_address).Write(source);
}

} // namespace rvv::execution
