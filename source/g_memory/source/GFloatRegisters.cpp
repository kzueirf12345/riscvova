#include <g_memory/GRegisters.hpp>

namespace rvv::gmemory {
namespace {

constexpr config::GRegisterValue G_FLAGS_MASK = 0x1f;
constexpr config::GRegisterValue G_ROUND_MODE_MASK = 0x7;
constexpr unsigned G_ROUND_MODE_SHIFT = 5;
constexpr auto G_STATUS_MASK = G_FLAGS_MASK | (G_ROUND_MODE_MASK << G_ROUND_MODE_SHIFT);

} // namespace

std::expected<config::GRegisterValue, error::Error>
GRegisters::ReadFloat(const std::size_t g_index) const noexcept
{
    if (g_index >= g_float_bits_.size())
    {
        return std::unexpected(error::Error::GRegisterIndexInvalid);
    }
    return g_float_bits_[g_index];
}

std::expected<void, error::Error>
GRegisters::WriteFloat(
    const std::size_t g_index, const config::GRegisterValue g_bits
) noexcept
{
    if (g_index >= g_float_bits_.size())
    {
        return std::unexpected(error::Error::GRegisterIndexInvalid);
    }
    g_float_bits_[g_index] = g_bits;
    return {};
}

std::expected<config::GRegisterValue, error::Error>
GRegisters::ReadCSR(const std::uint32_t g_address) const noexcept
{
    switch (g_address)
    {
    case config::G_FFLAGS_CSR: return g_fcsr_ & G_FLAGS_MASK;
    case config::G_FRM_CSR:    return g_fcsr_ >> G_ROUND_MODE_SHIFT;
    case config::G_FCSR_CSR:   return g_fcsr_;
    default:                  return std::unexpected(error::Error::UnsupportedCSR);
    }
}

std::expected<void, error::Error>
GRegisters::WriteCSR(const std::uint32_t g_address, const config::GRegisterValue g_value) noexcept
{
    switch (g_address)
    {
    case config::G_FFLAGS_CSR:
        g_fcsr_ = (g_fcsr_ & ~G_FLAGS_MASK) | (g_value & G_FLAGS_MASK);
        break;
    case config::G_FRM_CSR:
        g_fcsr_ = (g_fcsr_ & G_FLAGS_MASK) | ((g_value & G_ROUND_MODE_MASK) << G_ROUND_MODE_SHIFT);
        break;
    case config::G_FCSR_CSR:
        g_fcsr_ = g_value & G_STATUS_MASK;
        break;
    default:
        return std::unexpected(error::Error::UnsupportedCSR);
    }

    return {};
}

} // namespace rvv::gmemory
