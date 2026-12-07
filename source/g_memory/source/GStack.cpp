#include <g_memory/GMemory.hpp>

namespace rvv::gmemory {

GMemory::GStack::GStack(GMemory& g_memory) noexcept
    : g_memory_(g_memory)
{}

GMemory::GAddress
GMemory::GStack::Bottom() const noexcept
{
    return G_BOTTOM;
}

GMemory::GAddress
GMemory::GStack::Top() const noexcept
{
    return G_TOP;
}

std::expected<void, error::Error>
GMemory::GStack::Read(const GAddress g_address, const std::span<std::byte> destination) const
{
    if (!Contains(g_address, destination.size()))
    {
        return std::unexpected(error::Error::GMemoryRangeInvalid);
    }

    return g_memory_.At(g_address).Read(destination);
}

std::expected<void, error::Error>
GMemory::GStack::Write(const GAddress g_address, const std::span<const std::byte> source) const
{
    if (!Contains(g_address, source.size()))
    {
        return std::unexpected(error::Error::GMemoryRangeInvalid);
    }

    return g_memory_.At(g_address).Write(source);
}

bool
GMemory::GStack::Contains(const GAddress g_address, const std::size_t size) noexcept
{
    return g_address >= G_BOTTOM && g_address <= G_TOP && size <= G_TOP - g_address;
}

} // namespace rvv::gmemory
