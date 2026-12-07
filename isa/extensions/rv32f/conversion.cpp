#include "FloatingPoint.hpp"

#include <bit>
#include <cmath>
#include <limits>

namespace rvv::extensions::rv32f {
namespace {

template <typename Result>
isa::ExecutionResult
ConvertToInteger(const GInstruction& g_instruction, execution::GuestContext& guest)
{
    RVV_ASSIGN_OR_RETURN(const auto mode, ResolveRoundingMode(g_instruction, guest));
    RVV_ASSIGN_OR_RETURN(const auto bits, guest.ReadFloatRegister(g_instruction.Rs1()));

    const HostFloatEnvironment host(mode);
    if (!host.IsReady())
    {
        return std::unexpected(error::Error::HostFloatEnvironmentUnavailable);
    }

    constexpr auto MINIMUM = std::numeric_limits<Result>::min();
    constexpr auto MAXIMUM = std::numeric_limits<Result>::max();
    auto result = MAXIMUM;
    auto flags = FLAG_INVALID;
    if (!IsNaN(bits))
    {
        const double value = std::bit_cast<float>(bits);
        const auto rounded = mode == RoundingMode::NearestMaxMagnitude
            ? std::round(value) : std::nearbyint(value);

        if (rounded < static_cast<double>(MINIMUM))
        {
            result = MINIMUM;
        }
        else if (rounded <= static_cast<double>(MAXIMUM))
        {
            result = static_cast<Result>(rounded);
            flags = rounded == value ? 0u : FLAG_INEXACT;
        }
    }

    RVV_RETURN_IF_ERROR(AccrueFlags(guest, flags));
    RVV_RETURN_IF_ERROR(guest.WriteIntegerRegister(g_instruction.Rd(), static_cast<GRegisterValue>(result)));
    return isa::ContinueAction{};
}

[[nodiscard]] float
RoundTieAway(const double exact, const float nearest) noexcept
{
    if (std::abs(static_cast<double>(nearest)) >= std::abs(exact))
    {
        return nearest;
    }

    const auto away = std::nextafter(nearest, std::copysign(std::numeric_limits<float>::infinity(), nearest));
    if (exact - nearest == away - exact)
    {
        return away;
    }
    return nearest;
}

template <typename Source>
isa::ExecutionResult
ConvertToFloat(const GInstruction& g_instruction, execution::GuestContext& guest)
{
    RVV_ASSIGN_OR_RETURN(const auto mode, ResolveRoundingMode(g_instruction, guest));
    RVV_ASSIGN_OR_RETURN(const auto bits, guest.ReadIntegerRegister(g_instruction.Rs1()));

    const HostFloatEnvironment host(mode);
    if (!host.IsReady())
    {
        return std::unexpected(error::Error::HostFloatEnvironmentUnavailable);
    }

    const auto source = static_cast<Source>(bits);
    const volatile float rounded = static_cast<float>(source);
    const auto exact = static_cast<double>(source);
    const float result = mode == RoundingMode::NearestMaxMagnitude ? RoundTieAway(exact, rounded) : rounded;
    const auto flags = static_cast<double>(result) == exact ? 0u : FLAG_INEXACT;

    RVV_RETURN_IF_ERROR(AccrueFlags(guest, flags));
    RVV_RETURN_IF_ERROR(guest.WriteFloatRegister(g_instruction.Rd(), std::bit_cast<GRegisterValue>(result)));
    return isa::ContinueAction{};
}

} // namespace

isa::ExecutionResult
Execute_FCVT_W_S(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ConvertToInteger<std::int32_t>(GInstruction(raw), guest);
}

isa::ExecutionResult
Execute_FCVT_WU_S(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ConvertToInteger<GRegisterValue>(GInstruction(raw), guest);
}

isa::ExecutionResult
Execute_FCVT_S_W(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ConvertToFloat<std::int32_t>(GInstruction(raw), guest);
}

isa::ExecutionResult
Execute_FCVT_S_WU(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ConvertToFloat<GRegisterValue>(GInstruction(raw), guest);
}

} // namespace rvv::extensions::rv32f
