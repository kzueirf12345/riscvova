#include <algorithm>
#include <bit>
#include <cstdint>

#include <extension_tools/IntegerExecution.hpp>

namespace rvv::extensions::rv32zbb {
namespace {

using config::GRegisterValue;
using extension_tools::ExecuteImmediate;
using extension_tools::ExecuteRegister;
using extension_tools::GInstruction;

constexpr GRegisterValue SHIFT_MASK = 0x1f;
constexpr GRegisterValue BYTE_MASK = 0xff;

template <typename Operation>
isa::ExecutionResult
ExecuteUnary(const GInstruction& g_instruction, execution::GuestContext& guest, const Operation operation)
{
    RVV_ASSIGN_OR_RETURN(const auto g_value, guest.ReadIntegerRegister(g_instruction.Rs1()));
    RVV_RETURN_IF_ERROR(guest.WriteIntegerRegister(g_instruction.Rd(), operation(g_value)));
    return isa::ContinueAction{};
}

[[nodiscard]] GRegisterValue
OrCombineBytes(GRegisterValue g_value) noexcept
{
    GRegisterValue g_result = 0;
    for (unsigned shift = 0; shift < 32; shift += 8)
    {
        if ((g_value & BYTE_MASK) != 0)
        {
            g_result |= BYTE_MASK << shift;
        }
        g_value >>= 8;
    }
    return g_result;
}

[[nodiscard]] GRegisterValue
RotateRight(const GRegisterValue g_value, const GRegisterValue g_count) noexcept
{
    return std::rotr(g_value, static_cast<int>(g_count & SHIFT_MASK));
}

} // namespace

isa::ExecutionResult
Execute_ANDN(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteRegister(GInstruction(raw), guest, [](auto lhs, auto rhs) { return lhs & ~rhs; });
}

isa::ExecutionResult
Execute_ORN(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteRegister(GInstruction(raw), guest, [](auto lhs, auto rhs) { return lhs | ~rhs; });
}

isa::ExecutionResult
Execute_XNOR(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteRegister(GInstruction(raw), guest, [](auto lhs, auto rhs) { return ~(lhs ^ rhs); });
}

isa::ExecutionResult
Execute_CLZ(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteUnary(GInstruction(raw), guest, std::countl_zero<GRegisterValue>);
}

isa::ExecutionResult
Execute_CTZ(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteUnary(GInstruction(raw), guest, std::countr_zero<GRegisterValue>);
}

isa::ExecutionResult
Execute_CPOP(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteUnary(GInstruction(raw), guest, std::popcount<GRegisterValue>);
}

isa::ExecutionResult
Execute_MAX(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteRegister(GInstruction(raw), guest, [](auto lhs, auto rhs) { return std::max<std::int32_t>(lhs, rhs); });
}

isa::ExecutionResult
Execute_MAXU(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteRegister(GInstruction(raw), guest, [](auto lhs, auto rhs) { return std::max(lhs, rhs); });
}

isa::ExecutionResult
Execute_MIN(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteRegister(GInstruction(raw), guest, [](auto lhs, auto rhs) { return std::min<std::int32_t>(lhs, rhs); });
}

isa::ExecutionResult
Execute_MINU(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteRegister(GInstruction(raw), guest, [](auto lhs, auto rhs) { return std::min(lhs, rhs); });
}

isa::ExecutionResult
Execute_SEXT_B(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteUnary(GInstruction(raw), guest, [](auto value) { return static_cast<std::int8_t>(value); });
}

isa::ExecutionResult
Execute_SEXT_H(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteUnary(GInstruction(raw), guest, [](auto value) { return static_cast<std::int16_t>(value); });
}

isa::ExecutionResult
Execute_ROL(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteRegister(GInstruction(raw), guest, [](auto value, auto count) {
        return std::rotl(value, static_cast<int>(count & SHIFT_MASK));
    });
}

isa::ExecutionResult
Execute_ROR(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteRegister(GInstruction(raw), guest, RotateRight);
}

isa::ExecutionResult
Execute_ORC_B(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteUnary(GInstruction(raw), guest, OrCombineBytes);
}

isa::ExecutionResult
Execute_ZEXT_H(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteUnary(GInstruction(raw), guest, [](auto value) { return static_cast<std::uint16_t>(value); });
}

isa::ExecutionResult
Execute_REV8(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteUnary(GInstruction(raw), guest, std::byteswap<GRegisterValue>);
}

isa::ExecutionResult
Execute_RORI(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteImmediate<&GInstruction::Shamt>(GInstruction(raw), guest, RotateRight);
}

} // namespace rvv::extensions::rv32zbb
