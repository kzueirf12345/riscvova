#pragma once

#include "../ISystemCall.hpp"

namespace rvv::execution {

class WriteSystemCall final : public ISystemCall {
public:
    [[nodiscard]] SystemCallNumber
    Number() const noexcept override;

    [[nodiscard]] std::expected<SystemCallResult, error::Error>
    Handle(gmemory::GMemory& g_memory, gmemory::GRegisters& g_registers) const override;
};

} // namespace rvv::execution
