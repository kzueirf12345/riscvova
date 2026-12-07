#pragma once

#include <common/ErrorHandling.hpp>
#include <extension_tools/GInstruction.hpp>
#include <gpu/GuestContext.hpp>
#include <isa/plugin/InstructionExecution.hpp>

namespace rvv::extension_tools {

template <typename Operation>
isa::ExecutionResult
ExecuteRegister(const GInstruction& g_instruction, execution::GuestContext& guest, const Operation operation)
{
    RVV_ASSIGN_OR_RETURN(const auto g_lhs, guest.ReadIntegerRegister(g_instruction.Rs1()));
    RVV_ASSIGN_OR_RETURN(const auto g_rhs, guest.ReadIntegerRegister(g_instruction.Rs2()));

    RVV_RETURN_IF_ERROR(guest.WriteIntegerRegister(g_instruction.Rd(), operation(g_lhs, g_rhs)));
    return isa::ContinueAction{};
}

template <auto Immediate = &GInstruction::ImmediateI, typename Operation>
isa::ExecutionResult
ExecuteImmediate(const GInstruction& g_instruction, execution::GuestContext& guest, const Operation operation)
{
    RVV_ASSIGN_OR_RETURN(const auto g_lhs, guest.ReadIntegerRegister(g_instruction.Rs1()));
    const auto g_rhs = static_cast<config::GRegisterValue>((g_instruction.*Immediate)());

    RVV_RETURN_IF_ERROR(guest.WriteIntegerRegister(g_instruction.Rd(), operation(g_lhs, g_rhs)));
    return isa::ContinueAction{};
}

} // namespace rvv::extension_tools
