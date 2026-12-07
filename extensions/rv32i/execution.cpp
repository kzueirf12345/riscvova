#include <common/ErrorHandling.hpp>
#include <extension_tools/GInstruction.hpp>
#include <gpu/GuestContext.hpp>
#include <isa/plugin/InstructionExecution.hpp>

namespace rvv::extensions::rv32i {

isa::ExecutionResult
Execute_ADD(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    const extension_tools::GInstruction g_instruction(raw);
    RVV_ASSIGN_OR_RETURN(const auto lhs, guest.ReadRegister(g_instruction.Rs1()));

    RVV_ASSIGN_OR_RETURN(const auto rhs, guest.ReadRegister(g_instruction.Rs2()));

    RVV_RETURN_IF_ERROR(guest.WriteRegister(g_instruction.Rd(), lhs + rhs));

    return isa::ContinueAction{};
}

isa::ExecutionResult
Execute_ADDI(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    const extension_tools::GInstruction g_instruction(raw);
    RVV_ASSIGN_OR_RETURN(const auto lhs, guest.ReadRegister(g_instruction.Rs1()));

    const auto rhs = static_cast<config::GRegisterValue>(g_instruction.ImmediateI());
    RVV_RETURN_IF_ERROR(guest.WriteRegister(g_instruction.Rd(), lhs + rhs));

    return isa::ContinueAction{};
}

isa::ExecutionResult
Execute_ECALL(config::InstructionRaw, execution::GuestContext&)
{
    return isa::SystemCallAction{};
}

} // namespace rvv::extensions::rv32i
