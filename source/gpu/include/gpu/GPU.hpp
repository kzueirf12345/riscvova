#pragma once

#include <expected>
#include <optional>
#include <span>
#include <string>

#include <common/Config.hpp>
#include <common/Error.hpp>
#include <isa/plugin/ExecutionAction.hpp>
#include <isa/plugin/GDecodedInstruction.hpp>

namespace rvv::gmemory {
class GMemory;
class GRegisters;
}

namespace rvv::isa {
class IInstructionDecoder;
}

namespace rvv::execution {

class GuestContext;

class GPU {
public:
    GPU(gmemory::GMemory& g_memory, gmemory::GRegisters& g_registers,
        const isa::IInstructionDecoder& decoder) noexcept;

    [[nodiscard]] std::expected<void, error::Error>
    Prepare(std::span<const std::string> g_argv);

    [[nodiscard]] std::expected<int, error::Error>
    Run();

private:
    [[nodiscard]] std::expected<config::InstructionRaw, error::Error>
    FetchInstruction(config::GAddress g_pc) const;

    [[nodiscard]] std::expected<isa::GDecodedInstruction, error::Error>
    DecodeInstruction(config::InstructionRaw raw) const noexcept;

    [[nodiscard]] static std::expected<isa::ExecutionAction, error::Error>
    ExecuteInstruction(const isa::GDecodedInstruction& decoded, GuestContext& guest);

    [[nodiscard]] std::expected<std::optional<int>, error::Error>
    HandleSystemCall(const isa::ExecutionAction& action);

    [[nodiscard]] std::expected<void, error::Error>
    UpdatePC(config::GAddress g_pc, const isa::ExecutionAction& action);

    gmemory::GMemory& g_memory_;
    gmemory::GRegisters& g_registers_;
    const isa::IInstructionDecoder& decoder_;
};

} // namespace rvv::execution
