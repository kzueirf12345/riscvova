#pragma once

#include <cstddef>
#include <expected>

#include "ISystemCall.hpp"

namespace rvv::execution {

class SystemCallHandler {
public:
    [[nodiscard]] static std::expected<SystemCallResult, error::Error>
    Handle(gmemory::GMemory& g_memory, gmemory::GRegisters& g_registers);

private:
    static constexpr std::size_t G_SYSCALL_NUMBER_REGISTER_INDEX = 17;
};

} // namespace rvv::execution
