#include "ISystemCall.hpp"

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

    return g_registers.Read(G_FIRST_ARGUMENT_REGISTER_INDEX + argument_index);
}

} // namespace rvv::execution
