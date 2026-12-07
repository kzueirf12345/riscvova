#include "ExitSystemCall.hpp"

#include <common/ErrorHandling.hpp>

namespace rvv::execution {

SystemCallNumber
ExitSystemCall::Number() const noexcept
{
    return SystemCallNumber::Exit;
}

std::expected<SystemCallResult, error::Error>
ExitSystemCall::Handle(gmemory::GMemory&, gmemory::GRegisters& g_registers) const
{
    constexpr config::GRegisterValue EXIT_STATUS_MASK = 0xff;

    RVV_ASSIGN_OR_RETURN(const auto g_status, ReadArgument(g_registers, 0));

    return SystemCallResult{.exit_status = static_cast<int>(g_status & EXIT_STATUS_MASK)};
}

} // namespace rvv::execution
