#include "FloatingPoint.hpp"

#include <bit>
#include <cmath>
#include <functional>

namespace rvv::extensions::rv32f {
namespace {

template <typename Operation>
isa::ExecutionResult
RoundFloatResult(
    const GInstruction& g_instruction, execution::GuestContext& guest, const Operation operation
)
{
    RVV_ASSIGN_OR_RETURN(const auto mode, ResolveRoundingMode(g_instruction, guest));
    if (mode == RoundingMode::NearestMaxMagnitude)
    {
        return std::unexpected(error::Error::UnsupportedFloatRoundingMode);
    }

    const HostFloatEnvironment host(mode);
    if (!host.IsReady())
    {
        return std::unexpected(error::Error::HostFloatEnvironmentUnavailable);
    }

    // Materialize the result at binary32 precision before reading the host flags.
    const volatile float rounded = operation();
    const float value = rounded;
    const auto bits = std::bit_cast<GRegisterValue>(value);

    RVV_RETURN_IF_ERROR(AccrueFlags(guest, host.Flags()));
    RVV_RETURN_IF_ERROR(guest.WriteFloatRegister(g_instruction.Rd(), IsNaN(bits) ? CANONICAL_NAN : bits));
    return isa::ContinueAction{};
}

template <typename Operation>
isa::ExecutionResult
ExecuteBinary(const GInstruction& g_instruction, execution::GuestContext& guest, const Operation operation)
{
    RVV_ASSIGN_OR_RETURN(const auto lhs, guest.ReadFloatRegister(g_instruction.Rs1()));
    RVV_ASSIGN_OR_RETURN(const auto rhs, guest.ReadFloatRegister(g_instruction.Rs2()));
    return RoundFloatResult(g_instruction, guest, [=] {
        return operation(std::bit_cast<float>(lhs), std::bit_cast<float>(rhs));
    });
}

template <bool NegateProduct, bool NegateAddend>
isa::ExecutionResult
ExecuteFused(const GInstruction& g_instruction, execution::GuestContext& guest)
{
    RVV_ASSIGN_OR_RETURN(const auto lhs, guest.ReadFloatRegister(g_instruction.Rs1()));
    RVV_ASSIGN_OR_RETURN(const auto rhs, guest.ReadFloatRegister(g_instruction.Rs2()));
    RVV_ASSIGN_OR_RETURN(const auto addend, guest.ReadFloatRegister(g_instruction.Rs3()));

    const auto product_operand = NegateProduct ? lhs ^ SIGN_MASK : lhs;
    const auto addend_operand = NegateAddend ? addend ^ SIGN_MASK : addend;
    return RoundFloatResult(g_instruction, guest, [=] {
        const auto lhs_magnitude = lhs & ~SIGN_MASK;
        const auto rhs_magnitude = rhs & ~SIGN_MASK;
        if ((lhs_magnitude == EXPONENT_MASK && rhs_magnitude == 0)
            || (rhs_magnitude == EXPONENT_MASK && lhs_magnitude == 0))
        {
            // RISC-V requires invalid for infinity times zero even with a quiet NaN addend.
            std::feraiseexcept(FE_INVALID);
        }
        return std::fma(
            std::bit_cast<float>(product_operand), std::bit_cast<float>(rhs),
            std::bit_cast<float>(addend_operand)
        );
    });
}

} // namespace

isa::ExecutionResult
Execute_FADD_S(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteBinary(GInstruction(raw), guest, std::plus<float>{});
}

isa::ExecutionResult
Execute_FSUB_S(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteBinary(GInstruction(raw), guest, std::minus<float>{});
}

isa::ExecutionResult
Execute_FMUL_S(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteBinary(GInstruction(raw), guest, std::multiplies<float>{});
}

isa::ExecutionResult
Execute_FDIV_S(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteBinary(GInstruction(raw), guest, std::divides<float>{});
}

isa::ExecutionResult
Execute_FMADD_S(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteFused<false, false>(GInstruction(raw), guest);
}

isa::ExecutionResult
Execute_FMSUB_S(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteFused<false, true>(GInstruction(raw), guest);
}

isa::ExecutionResult
Execute_FNMSUB_S(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteFused<true, false>(GInstruction(raw), guest);
}

isa::ExecutionResult
Execute_FNMADD_S(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteFused<true, true>(GInstruction(raw), guest);
}

isa::ExecutionResult
Execute_FSQRT_S(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    const GInstruction g_instruction(raw);
    RVV_ASSIGN_OR_RETURN(const auto bits, guest.ReadFloatRegister(g_instruction.Rs1()));

    return RoundFloatResult(g_instruction, guest, [bits] {
        return std::sqrt(std::bit_cast<float>(bits));
    });
}

} // namespace rvv::extensions::rv32f
