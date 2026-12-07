#include <gpu/GuestContext.hpp>

#include <g_memory/GRegisters.hpp>

namespace rvv::execution {

GuestContext::GuestContext(gmemory::GRegisters& g_registers) noexcept
    : g_registers_(g_registers)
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

} // namespace rvv::execution
