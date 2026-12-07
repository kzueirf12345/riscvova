#include <common/ErrorHandling.hpp>
#include <extension_tools/GInstruction.hpp>
#include <gpu/GuestContext.hpp>
#include <isa/plugin/InstructionExecution.hpp>

namespace rvv::extensions::rv32i {

isa::ExecutionResult
Execute_LUI(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    const extension_tools::GInstruction g_instruction(raw);
    RVV_RETURN_IF_ERROR(guest.WriteIntegerRegister(g_instruction.Rd(), g_instruction.ImmediateU()));
    return isa::ContinueAction{};
}

isa::ExecutionResult
Execute_AUIPC(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    const extension_tools::GInstruction g_instruction(raw);
    const auto g_value = guest.GetPC() + g_instruction.ImmediateU();
    RVV_RETURN_IF_ERROR(guest.WriteIntegerRegister(g_instruction.Rd(), g_value));
    return isa::ContinueAction{};
}

isa::ExecutionResult
Execute_FENCE(config::InstructionRaw, execution::GuestContext&)
{
    return isa::ContinueAction{};
}

isa::ExecutionResult
Execute_ECALL(config::InstructionRaw, execution::GuestContext&)
{
    return isa::SystemCallAction{};
}

isa::ExecutionResult
Execute_EBREAK(config::InstructionRaw, execution::GuestContext&)
{
    return std::unexpected(error::Error::GuestBreakpoint);
}

} // namespace rvv::extensions::rv32i
