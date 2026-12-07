#include "FloatingPoint.hpp"

#include <bit>
#include <functional>

namespace rvv::extensions::rv32f {
namespace {

enum class FloatClass : GRegisterValue {
    NegativeInfinity  = 1u << 0,
    NegativeNormal    = 1u << 1,
    NegativeSubnormal = 1u << 2,
    NegativeZero      = 1u << 3,
    PositiveZero      = 1u << 4,
    PositiveSubnormal = 1u << 5,
    PositiveNormal    = 1u << 6,
    PositiveInfinity  = 1u << 7,
    SignalingNaN      = 1u << 8,
    QuietNaN          = 1u << 9,
};

[[nodiscard]] FloatClass
Classify(const GRegisterValue bits) noexcept
{
    const bool negative = (bits & SIGN_MASK) != 0;
    const auto magnitude = bits & ~SIGN_MASK;
    if (IsNaN(bits))
    {
        return IsSignalingNaN(bits) ? FloatClass::SignalingNaN : FloatClass::QuietNaN;
    }
    if (magnitude == EXPONENT_MASK)
    {
        return negative ? FloatClass::NegativeInfinity : FloatClass::PositiveInfinity;
    }
    if (magnitude == 0)
    {
        return negative ? FloatClass::NegativeZero : FloatClass::PositiveZero;
    }
    if ((magnitude & EXPONENT_MASK) == 0)
    {
        return negative ? FloatClass::NegativeSubnormal : FloatClass::PositiveSubnormal;
    }
    return negative ? FloatClass::NegativeNormal : FloatClass::PositiveNormal;
}

template <bool Maximum>
[[nodiscard]] GRegisterValue
SelectMinMax(const GRegisterValue lhs, const GRegisterValue rhs) noexcept
{
    if (IsNaN(lhs))
    {
        return IsNaN(rhs) ? CANONICAL_NAN : rhs;
    }
    if (IsNaN(rhs))
    {
        return lhs;
    }
    if (((lhs | rhs) & ~SIGN_MASK) == 0)
    {
        return Maximum ? lhs & rhs : lhs | rhs;
    }

    const bool lhs_is_less = std::bit_cast<float>(lhs) < std::bit_cast<float>(rhs);
    return lhs_is_less == Maximum ? rhs : lhs;
}

template <bool Maximum>
isa::ExecutionResult
ExecuteMinMax(const GInstruction& g_instruction, execution::GuestContext& guest)
{
    RVV_ASSIGN_OR_RETURN(const auto lhs, guest.ReadFloatRegister(g_instruction.Rs1()));
    RVV_ASSIGN_OR_RETURN(const auto rhs, guest.ReadFloatRegister(g_instruction.Rs2()));
    if (IsSignalingNaN(lhs) || IsSignalingNaN(rhs))
    {
        RVV_RETURN_IF_ERROR(AccrueFlags(guest, FLAG_INVALID));
    }

    RVV_RETURN_IF_ERROR(guest.WriteFloatRegister(g_instruction.Rd(), SelectMinMax<Maximum>(lhs, rhs)));
    return isa::ContinueAction{};
}

template <bool Quiet, typename Predicate>
isa::ExecutionResult
ExecuteComparison(
    const GInstruction& g_instruction, execution::GuestContext& guest, const Predicate predicate
)
{
    RVV_ASSIGN_OR_RETURN(const auto lhs, guest.ReadFloatRegister(g_instruction.Rs1()));
    RVV_ASSIGN_OR_RETURN(const auto rhs, guest.ReadFloatRegister(g_instruction.Rs2()));

    const bool unordered = IsNaN(lhs) || IsNaN(rhs);
    if (unordered && (!Quiet || IsSignalingNaN(lhs) || IsSignalingNaN(rhs)))
    {
        RVV_RETURN_IF_ERROR(AccrueFlags(guest, FLAG_INVALID));
    }
    const bool result = !unordered && predicate(std::bit_cast<float>(lhs), std::bit_cast<float>(rhs));
    RVV_RETURN_IF_ERROR(guest.WriteIntegerRegister(g_instruction.Rd(), result));
    return isa::ContinueAction{};
}

} // namespace

isa::ExecutionResult
Execute_FCLASS_S(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    const GInstruction g_instruction(raw);
    RVV_ASSIGN_OR_RETURN(const auto bits, guest.ReadFloatRegister(g_instruction.Rs1()));
    RVV_RETURN_IF_ERROR(guest.WriteIntegerRegister(g_instruction.Rd(), static_cast<GRegisterValue>(Classify(bits))));
    return isa::ContinueAction{};
}

isa::ExecutionResult
Execute_FMIN_S(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteMinMax<false>(GInstruction(raw), guest);
}

isa::ExecutionResult
Execute_FMAX_S(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteMinMax<true>(GInstruction(raw), guest);
}

isa::ExecutionResult
Execute_FEQ_S(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteComparison<true>(GInstruction(raw), guest, std::equal_to<float>{});
}

isa::ExecutionResult
Execute_FLT_S(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteComparison<false>(GInstruction(raw), guest, std::less<float>{});
}

isa::ExecutionResult
Execute_FLE_S(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteComparison<false>(GInstruction(raw), guest, std::less_equal<float>{});
}

} // namespace rvv::extensions::rv32f
