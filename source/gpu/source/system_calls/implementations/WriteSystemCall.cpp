#include "WriteSystemCall.hpp"

#include <algorithm>
#include <array>
#include <cerrno>
#include <span>

#include <unistd.h>

#include <common/ErrorHandling.hpp>
#include <g_memory/GMemory.hpp>

namespace rvv::execution {

SystemCallNumber
WriteSystemCall::Number() const noexcept
{
    return SystemCallNumber::Write;
}

std::expected<SystemCallResult, error::Error>
WriteSystemCall::Handle(gmemory::GMemory& g_memory, gmemory::GRegisters& g_registers) const
{
    RVV_ASSIGN_OR_RETURN(const auto g_fd, ReadArgument(g_registers, 0));
    if (g_fd != STDOUT_FILENO)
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
    const auto g_source = g_memory.At(g_address);
    if (!g_source.IsMapped(size))
    {
        return WriteResult(g_registers, -EFAULT);
    }

    std::array<std::byte, IO_BUFFER_SIZE> buffer;
    RVV_RETURN_IF_ERROR(g_source.Read(std::span{buffer}.first(size)));

    const auto count = ::write(STDOUT_FILENO, buffer.data(), size);
    if (count < 0)
    {
        return WriteResult(g_registers, -errno);
    }

    return WriteResult(g_registers, static_cast<std::int32_t>(count));
}

} // namespace rvv::execution
