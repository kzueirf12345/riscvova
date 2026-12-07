#include <cstdint>
#include <functional>
#include <limits>
#include <type_traits>

#include <extension_tools/IntegerExecution.hpp>

namespace rvv::extensions::rv32m {
namespace {

using config::GRegisterValue;
using extension_tools::ExecuteRegister;
using extension_tools::GInstruction;

constexpr auto WORD_BITS = std::numeric_limits<GRegisterValue>::digits;
constexpr auto DIVIDE_BY_ZERO_QUOTIENT = std::numeric_limits<GRegisterValue>::max();

template <typename Lhs, typename Rhs>
[[nodiscard]] GRegisterValue
MultiplyHigh(const GRegisterValue g_lhs, const GRegisterValue g_rhs) noexcept
{
    // One signed RV32 operand makes the full product fit in int64_t.
    using Product = std::conditional_t<std::is_signed_v<Lhs>, std::int64_t, std::uint64_t>;
    const auto lhs = static_cast<Product>(static_cast<Lhs>(g_lhs));
    const auto rhs = static_cast<Product>(static_cast<Rhs>(g_rhs));
    return static_cast<GRegisterValue>(static_cast<std::uint64_t>(lhs * rhs) >> WORD_BITS);
}

template <typename Operand, typename Operation>
[[nodiscard]] GRegisterValue
Divide(
    const GRegisterValue g_lhs, const GRegisterValue g_rhs,
    const GRegisterValue g_zero_result, const Operation operation
) noexcept
{
    if (g_rhs == 0)
    {
        return g_zero_result;
    }

    const std::int64_t lhs = static_cast<Operand>(g_lhs);
    const std::int64_t rhs = static_cast<Operand>(g_rhs);
    return static_cast<GRegisterValue>(operation(lhs, rhs));
}

} // namespace

isa::ExecutionResult
Execute_MUL(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteRegister(GInstruction(raw), guest, std::multiplies<GRegisterValue>{});
}

isa::ExecutionResult
Execute_MULH(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteRegister(GInstruction(raw), guest, MultiplyHigh<std::int32_t, std::int32_t>);
}

isa::ExecutionResult
Execute_MULHSU(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteRegister(GInstruction(raw), guest, MultiplyHigh<std::int32_t, GRegisterValue>);
}

isa::ExecutionResult
Execute_MULHU(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteRegister(GInstruction(raw), guest, MultiplyHigh<GRegisterValue, GRegisterValue>);
}

isa::ExecutionResult
Execute_DIV(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteRegister(GInstruction(raw), guest, [](const auto lhs, const auto rhs) {
        return Divide<std::int32_t>(lhs, rhs, DIVIDE_BY_ZERO_QUOTIENT, std::divides<>{});
    });
}

isa::ExecutionResult
Execute_DIVU(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteRegister(GInstruction(raw), guest, [](const auto lhs, const auto rhs) {
        return Divide<GRegisterValue>(lhs, rhs, DIVIDE_BY_ZERO_QUOTIENT, std::divides<>{});
    });
}

isa::ExecutionResult
Execute_REM(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteRegister(GInstruction(raw), guest, [](const auto lhs, const auto rhs) {
        return Divide<std::int32_t>(lhs, rhs, lhs, std::modulus<>{});
    });
}

isa::ExecutionResult
Execute_REMU(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteRegister(GInstruction(raw), guest, [](const auto lhs, const auto rhs) {
        return Divide<GRegisterValue>(lhs, rhs, lhs, std::modulus<>{});
    });
}

} // namespace rvv::extensions::rv32m
