#include <gpu/GPU.hpp>

#include "system_calls/SystemCallHandler.hpp"

#include <array>
#include <cstddef>
#include <variant>

#include <common/ErrorHandling.hpp>
#include <g_memory/GMemory.hpp>
#include <g_memory/GRegisters.hpp>
#include <gpu/GuestContext.hpp>
#include <isa/plugin/IInstructionDecoder.hpp>

namespace {

[[nodiscard]] constexpr rvv::config::InstructionRaw
InstructionFromLSB(
    const std::array<std::byte, rvv::config::G_INSTRUCTION_SIZE>& bytes
) noexcept
{
    rvv::config::InstructionRaw raw = 0;

    for (std::size_t byte_index = bytes.size(); byte_index > 0; --byte_index)
    {
        raw = (raw << 8) | std::to_integer<rvv::config::InstructionRaw>(bytes[byte_index - 1]);
    }

    return raw;
}

} // namespace

namespace rvv::execution {

GPU::GPU(
    gmemory::GMemory& g_memory, gmemory::GRegisters& g_registers,
    const isa::IInstructionDecoder& decoder
) noexcept
    : g_memory_(g_memory), g_registers_(g_registers), decoder_(decoder)
{}

std::expected<int, error::Error>
GPU::Run()
{
    GuestContext guest(g_registers_, g_memory_);
    for (;;)
    {
        const auto g_pc = g_registers_.GetPC();

        RVV_ASSIGN_OR_RETURN(const auto raw,         FetchInstruction(g_pc));
        RVV_ASSIGN_OR_RETURN(const auto decoded,     DecodeInstruction(raw));
        RVV_ASSIGN_OR_RETURN(const auto action,      ExecuteInstruction(decoded, guest));
        RVV_ASSIGN_OR_RETURN(const auto exit_status, HandleSystemCall(action));

        if (exit_status)
        {
            return *exit_status;
        }

        RVV_RETURN_IF_ERROR(UpdatePC(g_pc, action));
    }
}

std::expected<config::InstructionRaw, error::Error>
GPU::FetchInstruction(const config::GAddress g_pc) const
{
    if (g_pc % config::G_INSTRUCTION_SIZE != 0)
    {
        return std::unexpected(error::Error::GInstructionAddressInvalid);
    }

    std::array<std::byte, config::G_INSTRUCTION_SIZE> bytes{};
    RVV_RETURN_IF_ERROR(g_memory_.At(g_pc).Read(bytes));

    return InstructionFromLSB(bytes);
}

std::expected<isa::GDecodedInstruction, error::Error>
GPU::DecodeInstruction(const config::InstructionRaw raw) const noexcept
{
    const auto decoded = decoder_.Decode(raw);
    if (!decoded)
    {
        return std::unexpected(error::Error::UnsupportedInstruction);
    }

    return *decoded;
}

std::expected<isa::ExecutionAction, error::Error>
GPU::ExecuteInstruction(const isa::GDecodedInstruction& decoded, GuestContext& guest)
{
    return decoded.Execute(guest);
}

std::expected<std::optional<int>, error::Error>
GPU::HandleSystemCall(const isa::ExecutionAction& action)
{
    if (!std::holds_alternative<isa::SystemCallAction>(action))
    {
        return std::nullopt;
    }

    RVV_ASSIGN_OR_RETURN(const auto syscall, SystemCallHandler::Handle(g_memory_, g_registers_));
    return syscall.exit_status;
}

std::expected<void, error::Error>
GPU::UpdatePC(const config::GAddress g_pc, const isa::ExecutionAction& action)
{
    const auto* const jump = std::get_if<isa::JumpAction>(&action);
    const auto g_next_pc = jump
        ? jump->target
        : g_pc + static_cast<config::GAddress>(config::G_INSTRUCTION_SIZE);

    if (g_next_pc % config::G_INSTRUCTION_SIZE != 0)
    {
        return std::unexpected(error::Error::GInstructionAddressInvalid);
    }
    g_registers_.SetPC(g_next_pc);

    return {};
}

} // namespace rvv::execution
