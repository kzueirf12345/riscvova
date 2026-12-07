#pragma once

#include <expected>

#include <common/Config.hpp>
#include <common/Error.hpp>
#include <isa/plugin/ExecutionAction.hpp>

namespace rvv::execution {
class GuestContext;
}

namespace rvv::isa {

using ExecutionResult = std::expected<ExecutionAction, error::Error>;
using InstructionExecutor = ExecutionResult(config::InstructionRaw raw, execution::GuestContext& guest);

} // namespace rvv::isa
