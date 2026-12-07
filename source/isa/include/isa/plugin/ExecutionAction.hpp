#pragma once

#include <variant>

#include <common/Config.hpp>

namespace rvv::isa {

struct ContinueAction {};

struct JumpAction {
    config::GAddress target;
};

struct SystemCallAction {};

using ExecutionAction = std::variant<ContinueAction, JumpAction, SystemCallAction>;

} // namespace rvv::isa
