#include <cstdint>
#include <functional>

#include <common/ErrorHandling.hpp>
#include <extension_tools/GInstruction.hpp>
#include <gpu/GuestContext.hpp>
#include <isa/plugin/InstructionExecution.hpp>

namespace rvv::extensions::rv32i {
namespace {

using config::GAddress;
using config::GRegisterValue;
using extension_tools::GInstruction;

isa::ExecutionResult
JumpAndLink(const GInstruction& g_instruction, execution::GuestContext& guest, const GAddress g_target)
{
    constexpr auto INSTRUCTION_SIZE = static_cast<GAddress>(config::G_INSTRUCTION_SIZE);
    if (g_target % INSTRUCTION_SIZE != 0)
    {
        return std::unexpected(error::Error::GInstructionAddressInvalid);
    }

    RVV_RETURN_IF_ERROR(guest.WriteIntegerRegister(g_instruction.Rd(), guest.GetPC() + INSTRUCTION_SIZE));
    return isa::JumpAction{g_target};
}

template <typename Condition>
isa::ExecutionResult
Branch(const GInstruction& g_instruction, execution::GuestContext& guest, const Condition condition)
{
    RVV_ASSIGN_OR_RETURN(const auto g_lhs, guest.ReadIntegerRegister(g_instruction.Rs1()));
    RVV_ASSIGN_OR_RETURN(const auto g_rhs, guest.ReadIntegerRegister(g_instruction.Rs2()));

    if (condition(g_lhs, g_rhs))
    {
        return isa::JumpAction{guest.GetPC() + static_cast<GAddress>(g_instruction.ImmediateB())};
    }
    return isa::ContinueAction{};
}

} // namespace

isa::ExecutionResult
Execute_JAL(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    const GInstruction g_instruction(raw);
    const auto g_target = guest.GetPC() + static_cast<GAddress>(g_instruction.ImmediateJ());
    return JumpAndLink(g_instruction, guest, g_target);
}

isa::ExecutionResult
Execute_JALR(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    const GInstruction g_instruction(raw);
    RVV_ASSIGN_OR_RETURN(const auto g_base, guest.ReadIntegerRegister(g_instruction.Rs1()));
    const auto g_target = (g_base + static_cast<GAddress>(g_instruction.ImmediateI())) & ~GAddress{1};
    return JumpAndLink(g_instruction, guest, g_target);
}

isa::ExecutionResult
Execute_BEQ(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return Branch(GInstruction(raw), guest, std::equal_to<GRegisterValue>{});
}

isa::ExecutionResult
Execute_BNE(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return Branch(GInstruction(raw), guest, std::not_equal_to<GRegisterValue>{});
}

isa::ExecutionResult
Execute_BLT(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return Branch(GInstruction(raw), guest, std::less<std::int32_t>{});
}

isa::ExecutionResult
Execute_BGE(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return Branch(GInstruction(raw), guest, std::greater_equal<std::int32_t>{});
}

isa::ExecutionResult
Execute_BLTU(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return Branch(GInstruction(raw), guest, std::less<GRegisterValue>{});
}

isa::ExecutionResult
Execute_BGEU(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return Branch(GInstruction(raw), guest, std::greater_equal<GRegisterValue>{});
}

} // namespace rvv::extensions::rv32i
