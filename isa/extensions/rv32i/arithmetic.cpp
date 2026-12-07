#include <cstdint>
#include <functional>

#include <extension_tools/IntegerExecution.hpp>

namespace rvv::extensions::rv32i {
namespace {

using config::GRegisterValue;
using extension_tools::ExecuteImmediate;
using extension_tools::ExecuteRegister;
using extension_tools::GInstruction;

constexpr GRegisterValue SHIFT_MASK = 0x1f;

[[nodiscard]] GRegisterValue
ShiftLeft(const GRegisterValue g_value, const GRegisterValue g_count)
{
    return g_value << (g_count & SHIFT_MASK);
}

[[nodiscard]] GRegisterValue
ShiftRightLogical(const GRegisterValue g_value, const GRegisterValue g_count)
{
    return g_value >> (g_count & SHIFT_MASK);
}

[[nodiscard]] GRegisterValue
ShiftRightArithmetic(const GRegisterValue g_value, const GRegisterValue g_count)
{
    return static_cast<GRegisterValue>(static_cast<std::int32_t>(g_value) >> (g_count & SHIFT_MASK));
}

} // namespace

isa::ExecutionResult
Execute_ADDI(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteImmediate(GInstruction(raw), guest, std::plus<GRegisterValue>{});
}

isa::ExecutionResult
Execute_SLTI(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteImmediate(GInstruction(raw), guest, std::less<std::int32_t>{});
}

isa::ExecutionResult
Execute_SLTIU(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteImmediate(GInstruction(raw), guest, std::less<GRegisterValue>{});
}

isa::ExecutionResult
Execute_XORI(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteImmediate(GInstruction(raw), guest, std::bit_xor<GRegisterValue>{});
}

isa::ExecutionResult
Execute_ORI(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteImmediate(GInstruction(raw), guest, std::bit_or<GRegisterValue>{});
}

isa::ExecutionResult
Execute_ANDI(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteImmediate(GInstruction(raw), guest, std::bit_and<GRegisterValue>{});
}

isa::ExecutionResult
Execute_SLLI(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteImmediate<&GInstruction::Shamt>(GInstruction(raw), guest, ShiftLeft);
}

isa::ExecutionResult
Execute_SRLI(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteImmediate<&GInstruction::Shamt>(GInstruction(raw), guest, ShiftRightLogical);
}

isa::ExecutionResult
Execute_SRAI(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteImmediate<&GInstruction::Shamt>(GInstruction(raw), guest, ShiftRightArithmetic);
}

isa::ExecutionResult
Execute_ADD(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteRegister(GInstruction(raw), guest, std::plus<GRegisterValue>{});
}

isa::ExecutionResult
Execute_SUB(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteRegister(GInstruction(raw), guest, std::minus<GRegisterValue>{});
}

isa::ExecutionResult
Execute_SLL(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteRegister(GInstruction(raw), guest, ShiftLeft);
}

isa::ExecutionResult
Execute_SLT(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteRegister(GInstruction(raw), guest, std::less<std::int32_t>{});
}

isa::ExecutionResult
Execute_SLTU(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteRegister(GInstruction(raw), guest, std::less<GRegisterValue>{});
}

isa::ExecutionResult
Execute_XOR(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteRegister(GInstruction(raw), guest, std::bit_xor<GRegisterValue>{});
}

isa::ExecutionResult
Execute_SRL(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteRegister(GInstruction(raw), guest, ShiftRightLogical);
}

isa::ExecutionResult
Execute_SRA(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteRegister(GInstruction(raw), guest, ShiftRightArithmetic);
}

isa::ExecutionResult
Execute_OR(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteRegister(GInstruction(raw), guest, std::bit_or<GRegisterValue>{});
}

isa::ExecutionResult
Execute_AND(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteRegister(GInstruction(raw), guest, std::bit_and<GRegisterValue>{});
}

} // namespace rvv::extensions::rv32i
