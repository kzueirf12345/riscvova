#include <common/ErrorHandling.hpp>
#include <extension_tools/GInstruction.hpp>
#include <gpu/GuestContext.hpp>
#include <isa/plugin/InstructionExecution.hpp>

namespace rvv::extensions::rv32zicsr {
namespace {

using config::GRegisterValue;
using extension_tools::GInstruction;

enum class Operation { Write, Set, Clear };

template <Operation OperationKind, bool Immediate>
isa::ExecutionResult
ExecuteCSR(const GInstruction& g_instruction, execution::GuestContext& guest)
{
    GRegisterValue g_source = g_instruction.Zimm();
    if constexpr (!Immediate)
    {
        RVV_ASSIGN_OR_RETURN(const auto g_value, guest.ReadIntegerRegister(g_instruction.Rs1()));
        g_source = g_value;
    }

    const auto g_csr = g_instruction.Csr();
    GRegisterValue g_previous = 0;
    if (OperationKind != Operation::Write || g_instruction.Rd() != config::G_ZERO_REGISTER_INDEX)
    {
        RVV_ASSIGN_OR_RETURN(g_previous, guest.ReadCSR(g_csr));
    }

    if constexpr (OperationKind == Operation::Write)
    {
        RVV_RETURN_IF_ERROR(guest.WriteCSR(g_csr, g_source));
    }
    else if (g_instruction.Rs1() != config::G_ZERO_REGISTER_INDEX)
    {
        const auto g_next = OperationKind == Operation::Set ? g_previous | g_source : g_previous & ~g_source;
        RVV_RETURN_IF_ERROR(guest.WriteCSR(g_csr, g_next));
    }

    RVV_RETURN_IF_ERROR(guest.WriteIntegerRegister(g_instruction.Rd(), g_previous));
    return isa::ContinueAction{};
}

} // namespace

isa::ExecutionResult
Execute_CSRRW(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteCSR<Operation::Write, false>(GInstruction(raw), guest);
}

isa::ExecutionResult
Execute_CSRRS(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteCSR<Operation::Set, false>(GInstruction(raw), guest);
}

isa::ExecutionResult
Execute_CSRRC(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteCSR<Operation::Clear, false>(GInstruction(raw), guest);
}

isa::ExecutionResult
Execute_CSRRWI(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteCSR<Operation::Write, true>(GInstruction(raw), guest);
}

isa::ExecutionResult
Execute_CSRRSI(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteCSR<Operation::Set, true>(GInstruction(raw), guest);
}

isa::ExecutionResult
Execute_CSRRCI(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return ExecuteCSR<Operation::Clear, true>(GInstruction(raw), guest);
}

} // namespace rvv::extensions::rv32zicsr
