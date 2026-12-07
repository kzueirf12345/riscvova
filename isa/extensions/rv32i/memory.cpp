#include <array>
#include <cstddef>
#include <cstdint>

#include <common/ErrorHandling.hpp>
#include <extension_tools/GInstruction.hpp>
#include <gpu/GuestContext.hpp>
#include <isa/plugin/InstructionExecution.hpp>

namespace rvv::extensions::rv32i {
namespace {

using config::GAddress;
using config::GRegisterValue;
using extension_tools::GInstruction;

template <typename Value>
isa::ExecutionResult
Load(const GInstruction& g_instruction, execution::GuestContext& guest)
{
    RVV_ASSIGN_OR_RETURN(const auto g_base, guest.ReadIntegerRegister(g_instruction.Rs1()));
    const auto g_address = g_base + static_cast<GAddress>(g_instruction.ImmediateI());

    std::array<std::byte, sizeof(Value)> g_bytes{};
    RVV_RETURN_IF_ERROR(guest.ReadMemory(g_address, g_bytes));

    GRegisterValue g_bits = 0;
    for (std::size_t index = 0; index < g_bytes.size(); ++index)
    {
        g_bits |= std::to_integer<GRegisterValue>(g_bytes[index]) << (index * 8);
    }

    const auto g_value = static_cast<GRegisterValue>(static_cast<Value>(g_bits));
    RVV_RETURN_IF_ERROR(guest.WriteIntegerRegister(g_instruction.Rd(), g_value));
    return isa::ContinueAction{};
}

template <std::size_t Size>
isa::ExecutionResult
Store(const GInstruction& g_instruction, execution::GuestContext& guest)
{
    RVV_ASSIGN_OR_RETURN(const auto g_base, guest.ReadIntegerRegister(g_instruction.Rs1()));
    RVV_ASSIGN_OR_RETURN(const auto g_value, guest.ReadIntegerRegister(g_instruction.Rs2()));
    const auto g_address = g_base + static_cast<GAddress>(g_instruction.ImmediateS());

    std::array<std::byte, Size> g_bytes{};
    for (std::size_t index = 0; index < g_bytes.size(); ++index)
    {
        g_bytes[index] = static_cast<std::byte>((g_value >> (index * 8)) & 0xff);
    }

    RVV_RETURN_IF_ERROR(guest.WriteMemory(g_address, g_bytes));
    return isa::ContinueAction{};
}

} // namespace

isa::ExecutionResult
Execute_LB(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return Load<std::int8_t>(GInstruction(raw), guest);
}

isa::ExecutionResult
Execute_LH(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return Load<std::int16_t>(GInstruction(raw), guest);
}

isa::ExecutionResult
Execute_LW(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return Load<GRegisterValue>(GInstruction(raw), guest);
}

isa::ExecutionResult
Execute_LBU(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return Load<std::uint8_t>(GInstruction(raw), guest);
}

isa::ExecutionResult
Execute_LHU(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return Load<std::uint16_t>(GInstruction(raw), guest);
}

isa::ExecutionResult
Execute_SB(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return Store<1>(GInstruction(raw), guest);
}

isa::ExecutionResult
Execute_SH(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return Store<2>(GInstruction(raw), guest);
}

isa::ExecutionResult
Execute_SW(const config::InstructionRaw raw, execution::GuestContext& guest)
{
    return Store<4>(GInstruction(raw), guest);
}

} // namespace rvv::extensions::rv32i
