#pragma once

#include <isa/plugin/Encoding.hpp>
#include <isa/plugin/InstructionExecution.hpp>

namespace rvv::isa {

class GDecodedInstruction {
public:
    GDecodedInstruction(
        const config::InstructionRaw raw,
        const InstructionFormat format,
        InstructionExecutor& execute
    ) noexcept
        : raw_(raw), format_(format), execute_(&execute)
    {}

    [[nodiscard]] config::InstructionRaw
    Raw() const noexcept
    {
        return raw_;
    }

    [[nodiscard]] InstructionFormat
    Format() const noexcept
    {
        return format_;
    }

    [[nodiscard]] ExecutionResult
    Execute(execution::GuestContext& guest) const
    {
        return execute_(raw_, guest);
    }

private:
    config::InstructionRaw raw_;
    InstructionFormat format_;
    InstructionExecutor* execute_;
};

} // namespace rvv::isa
