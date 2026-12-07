#pragma once

#include <isa/plugin/Encoding.hpp>
#include <isa/plugin/InstructionExecution.hpp>

namespace rvv::isa {

class GDecodedInstruction {
public:
    GDecodedInstruction(
        config::InstructionRaw raw,
        InstructionFormat format,
        InstructionExecutor& execute) noexcept;

    [[nodiscard]] config::InstructionRaw
    Raw() const noexcept;
    [[nodiscard]] InstructionFormat
    Format() const noexcept;

    [[nodiscard]] ExecutionResult
    Execute(execution::GuestContext& guest) const;

private:
    config::InstructionRaw raw_;
    InstructionFormat format_;
    InstructionExecutor* execute_;
};

} // namespace rvv::isa
