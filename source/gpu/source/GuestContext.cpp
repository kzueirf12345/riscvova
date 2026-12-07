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
GuestContext::ReadRegister(const std::size_t g_index) const noexcept
{
    return g_registers_.Read(g_index);
}

std::expected<void, error::Error>
GuestContext::WriteRegister(
    const std::size_t g_index, const config::GRegisterValue g_value
) noexcept
{
    return g_registers_.Write(g_index, g_value);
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
