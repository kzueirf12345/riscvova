#pragma once

#include "../ISystemCall.hpp"

namespace rvv::execution {

class ExitSystemCall final : public ISystemCall {
public:
    [[nodiscard]] SystemCallNumber
    Number() const noexcept override;
    [[nodiscard]] std::expected<SystemCallResult, error::Error>
    Handle(gmemory::GMemory&, gmemory::GRegisters& g_registers) const override;
};

} // namespace rvv::execution
