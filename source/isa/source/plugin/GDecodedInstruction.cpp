#include <isa/plugin/GDecodedInstruction.hpp>

namespace rvv::isa {

GDecodedInstruction::GDecodedInstruction(
    const config::InstructionRaw raw,
    const InstructionFormat format,
    InstructionExecutor& execute
) noexcept
    : raw_(raw), format_(format), execute_(&execute)
{}

config::InstructionRaw
GDecodedInstruction::Raw() const noexcept
{
    return raw_;
}

InstructionFormat
GDecodedInstruction::Format() const noexcept
{
    return format_;
}

ExecutionResult
GDecodedInstruction::Execute(execution::GuestContext& guest) const
{
    return execute_(raw_, guest);
}

} // namespace rvv::isa
