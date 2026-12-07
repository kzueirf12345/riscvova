#include "FloatingPoint.hpp"

#include <limits>

namespace rvv::extensions::rv32f {
namespace {

static_assert(std::numeric_limits<float>::is_iec559 && sizeof(float) == sizeof(GRegisterValue));

[[nodiscard]] int
HostRoundingMode(const RoundingMode mode) noexcept
{
    switch (mode)
    {
    case RoundingMode::TowardZero: return FE_TOWARDZERO;
    case RoundingMode::Down:       return FE_DOWNWARD;
    case RoundingMode::Up:         return FE_UPWARD;
    default:                      return FE_TONEAREST;
    }
}

} // namespace

bool
IsNaN(const GRegisterValue bits) noexcept
{
    return (bits & ~SIGN_MASK) > EXPONENT_MASK;
}

bool
IsSignalingNaN(const GRegisterValue bits) noexcept
{
    return IsNaN(bits) && (bits & QUIET_NAN_BIT) == 0;
}

std::expected<RoundingMode, error::Error>
ResolveRoundingMode(const GInstruction& g_instruction, const execution::GuestContext& guest)
{
    auto mode = g_instruction.Rm();
    if (mode == static_cast<GRegisterValue>(RoundingMode::Dynamic))
    {
        RVV_ASSIGN_OR_RETURN(mode, guest.ReadCSR(config::G_FRM_CSR));
    }
    if (mode > static_cast<GRegisterValue>(RoundingMode::NearestMaxMagnitude))
    {
        return std::unexpected(error::Error::UnsupportedFloatRoundingMode);
    }

    return static_cast<RoundingMode>(mode);
}

std::expected<void, error::Error>
AccrueFlags(execution::GuestContext& guest, const GRegisterValue flags)
{
    if (flags == 0)
    {
        return {};
    }

    RVV_ASSIGN_OR_RETURN(const auto old_flags, guest.ReadCSR(config::G_FFLAGS_CSR));
    return guest.WriteCSR(config::G_FFLAGS_CSR, old_flags | flags);
}

HostFloatEnvironment::HostFloatEnvironment(const RoundingMode mode) noexcept
    : saved_valid_(std::feholdexcept(&saved_) == 0),
      ready_(saved_valid_ && std::fesetround(HostRoundingMode(mode)) == 0)
{}

HostFloatEnvironment::~HostFloatEnvironment()
{
    if (saved_valid_)
    {
        std::fesetenv(&saved_);
    }
}

bool
HostFloatEnvironment::IsReady() const noexcept
{
    return ready_;
}

GRegisterValue
HostFloatEnvironment::Flags() const noexcept
{
    const auto flags = std::fetestexcept(FE_ALL_EXCEPT);
    return ((flags & FE_INEXACT)   ? FLAG_INEXACT        : 0u)
         | ((flags & FE_UNDERFLOW) ? FLAG_UNDERFLOW      : 0u)
         | ((flags & FE_OVERFLOW)  ? FLAG_OVERFLOW       : 0u)
         | ((flags & FE_DIVBYZERO) ? FLAG_DIVIDE_BY_ZERO : 0u)
         | ((flags & FE_INVALID)   ? FLAG_INVALID        : 0u);
}

} // namespace rvv::extensions::rv32f
