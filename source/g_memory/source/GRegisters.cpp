#include <g_memory/GRegisters.hpp>

namespace rvv::gmemory {

std::expected<config::GRegisterValue, error::Error>
GRegisters::ReadInteger(const std::size_t g_index) const noexcept
{
    if (g_index >= g_values_.size())
    {
        return std::unexpected(error::Error::GRegisterIndexInvalid);
    }
    return g_values_[g_index];
}

std::expected<void, error::Error>
GRegisters::WriteInteger(const std::size_t g_index, const config::GRegisterValue g_value) noexcept
{
    if (g_index >= g_values_.size())
    {
        return std::unexpected(error::Error::GRegisterIndexInvalid);
    }
    if (g_index != config::G_ZERO_REGISTER_INDEX)
    {
        g_values_[g_index] = g_value;
    }
    return {};
}

config::GAddress
GRegisters::GetPC() const noexcept
{
    return g_pc_;
}

void
GRegisters::SetPC(const config::GAddress g_pc) noexcept
{
    g_pc_ = g_pc;
}

} // namespace rvv::gmemory
