#include "ReadSystemCall.hpp"

#include <algorithm>
#include <array>
#include <cerrno>
#include <span>

#include <unistd.h>

#include <common/ErrorHandling.hpp>
#include <g_memory/GMemory.hpp>

namespace rvv::execution {

SystemCallNumber
ReadSystemCall::Number() const noexcept
{
    return SystemCallNumber::Read;
}

std::expected<SystemCallResult, error::Error>
ReadSystemCall::Handle(gmemory::GMemory& g_memory, gmemory::GRegisters& g_registers) const
{
    RVV_ASSIGN_OR_RETURN(const auto g_fd, ReadArgument(g_registers, 0));
    if (g_fd != STDIN_FILENO)
    {
        return WriteResult(g_registers, -EBADF);
    }

    RVV_ASSIGN_OR_RETURN(const auto g_address, ReadArgument(g_registers, 1));
    RVV_ASSIGN_OR_RETURN(const auto g_count, ReadArgument(g_registers, 2));
    if (g_count == 0)
    {
        return WriteResult(g_registers, 0);
    }

    const auto size = std::min<std::size_t>(g_count, IO_BUFFER_SIZE);
    const auto g_destination = g_memory.At(g_address);
    if (!g_destination.IsMapped(size))
    {
        return WriteResult(g_registers, -EFAULT);
    }

    std::array<std::byte, IO_BUFFER_SIZE> buffer;
    const auto count = ::read(STDIN_FILENO, buffer.data(), size);
    if (count < 0)
    {
        return WriteResult(g_registers, -errno);
    }

    RVV_RETURN_IF_ERROR(g_destination.Write(
        std::span{buffer}.first(static_cast<std::size_t>(count))
    ));
    return WriteResult(g_registers, static_cast<std::int32_t>(count));
}

} // namespace rvv::execution
