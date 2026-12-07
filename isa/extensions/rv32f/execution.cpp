#include "FloatingPoint.hpp"

#include <array>
#include <cstddef>

namespace rvv::extensions::rv32f {
namespace {

using config::GAddress;
using FloatBytes = std::array<std::byte, sizeof(GRegisterValue)>;

template <typename Operation>
isa::ExecutionResult
SignInject(const GInstruction& g_instruction, execution::GuestContext& guest, const Operation operation)
{
    RVV_ASSIGN_OR_RETURN(const auto lhs, guest.ReadFloatRegister(g_instruction.Rs1()));
    RVV_ASSIGN_OR_RETURN(const auto rhs, guest.ReadFloatRegister(g_instruction.Rs2()));

    const auto bits = (lhs & ~SIGN_MASK) | (operation(lhs, rhs) & SIGN_MASK);
    RVV_RETURN_IF_ERROR(guest.WriteFloatRegister(g_instruction.Rd(), bits));
    return isa::ContinueAction{};
}

} // namespace

isa::ExecutionResult
Execute_FLW(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    const GInstruction g_instruction(raw);
    RVV_ASSIGN_OR_RETURN(const auto g_base, guest.ReadIntegerRegister(g_instruction.Rs1()));
    const auto g_address = g_base + static_cast<GAddress>(g_instruction.ImmediateI());

    FloatBytes bytes{};
    RVV_RETURN_IF_ERROR(guest.ReadMemory(g_address, bytes));

    GRegisterValue bits = 0;
    for (std::size_t index = 0; index < bytes.size(); ++index)
    {
        bits |= std::to_integer<GRegisterValue>(bytes[index]) << (index * 8);
    }

    RVV_RETURN_IF_ERROR(guest.WriteFloatRegister(g_instruction.Rd(), bits));
    return isa::ContinueAction{};
}

isa::ExecutionResult
Execute_FSW(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    const GInstruction g_instruction(raw);
    RVV_ASSIGN_OR_RETURN(const auto g_base, guest.ReadIntegerRegister(g_instruction.Rs1()));
    RVV_ASSIGN_OR_RETURN(const auto bits, guest.ReadFloatRegister(g_instruction.Rs2()));
    const auto g_address = g_base + static_cast<GAddress>(g_instruction.ImmediateS());

    FloatBytes bytes{};
    for (std::size_t index = 0; index < bytes.size(); ++index)
    {
        bytes[index] = static_cast<std::byte>((bits >> (index * 8)) & 0xffu);
    }

    RVV_RETURN_IF_ERROR(guest.WriteMemory(g_address, bytes));
    return isa::ContinueAction{};
}

isa::ExecutionResult
Execute_FMV_X_W(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    const GInstruction g_instruction(raw);
    RVV_ASSIGN_OR_RETURN(const auto bits, guest.ReadFloatRegister(g_instruction.Rs1()));
    RVV_RETURN_IF_ERROR(guest.WriteIntegerRegister(g_instruction.Rd(), bits));
    return isa::ContinueAction{};
}

isa::ExecutionResult
Execute_FMV_W_X(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    const GInstruction g_instruction(raw);
    RVV_ASSIGN_OR_RETURN(const auto bits, guest.ReadIntegerRegister(g_instruction.Rs1()));
    RVV_RETURN_IF_ERROR(guest.WriteFloatRegister(g_instruction.Rd(), bits));
    return isa::ContinueAction{};
}

isa::ExecutionResult
Execute_FSGNJ_S(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return SignInject(GInstruction(raw), guest, [](auto, auto rhs) { return rhs; });
}

isa::ExecutionResult
Execute_FSGNJN_S(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return SignInject(GInstruction(raw), guest, [](auto, auto rhs) { return ~rhs; });
}

isa::ExecutionResult
Execute_FSGNJX_S(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return SignInject(GInstruction(raw), guest, [](auto lhs, auto rhs) { return lhs ^ rhs; });
}

} // namespace rvv::extensions::rv32f
