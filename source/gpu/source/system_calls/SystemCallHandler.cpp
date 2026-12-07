#include "SystemCallHandler.hpp"

#include "implementations/ExitSystemCall.hpp"
#include "implementations/ReadSystemCall.hpp"
#include "implementations/WriteSystemCall.hpp"

#include <common/ErrorHandling.hpp>
#include <g_memory/GRegisters.hpp>

namespace rvv::execution {

namespace {

const ExitSystemCall EXIT_SYSTEM_CALL;
const ReadSystemCall READ_SYSTEM_CALL;
const WriteSystemCall WRITE_SYSTEM_CALL;
constexpr const ISystemCall* SYSTEM_CALLS[] = {&READ_SYSTEM_CALL, &WRITE_SYSTEM_CALL, &EXIT_SYSTEM_CALL};

} // namespace

std::expected<SystemCallResult, error::Error>
SystemCallHandler::Handle(gmemory::GMemory& g_memory, gmemory::GRegisters& g_registers)
{
    RVV_ASSIGN_OR_RETURN(const auto g_syscall, g_registers.ReadInteger(G_SYSCALL_NUMBER_REGISTER_INDEX));

    const auto number = static_cast<SystemCallNumber>(g_syscall);
    for (const auto* const syscall : SYSTEM_CALLS)
    {
        if (syscall->Number() == number)
        {
            return syscall->Handle(g_memory, g_registers);
        }
    }

    return std::unexpected(error::Error::UnsupportedSystemCall);
}

} // namespace rvv::execution
