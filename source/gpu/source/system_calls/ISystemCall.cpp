#include "ISystemCall.hpp"

#include <common/ErrorHandling.hpp>
#include <g_memory/GRegisters.hpp>

namespace rvv::execution {

ISystemCall::~ISystemCall() = default;

std::expected<config::GRegisterValue, error::Error>
ISystemCall::ReadArgument(
    const gmemory::GRegisters& g_registers, const std::size_t argument_index
) noexcept
{
    if (argument_index >= G_ARGUMENT_REGISTER_COUNT)
    {
        return std::unexpected(error::Error::GRegisterIndexInvalid);
    }

    return g_registers.ReadInteger(G_FIRST_ARGUMENT_REGISTER_INDEX + argument_index);
}

std::expected<SystemCallResult, error::Error>
ISystemCall::WriteResult(gmemory::GRegisters& g_registers, const std::int32_t g_result)
{
    RVV_RETURN_IF_ERROR(g_registers.WriteInteger(
        G_FIRST_ARGUMENT_REGISTER_INDEX, static_cast<config::GRegisterValue>(g_result)
    ));
    return SystemCallResult{};
}

} // namespace rvv::execution
