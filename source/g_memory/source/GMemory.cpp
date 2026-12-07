#include <g_memory/GMemory.hpp>

#include <common/ErrorHandling.hpp>

#include <algorithm>
#include <iterator>
#include <new>

namespace rvv::gmemory {

GMemory::Region::Region(const std::size_t region_size)
    : bytes(std::make_unique<std::byte[]>(region_size)), size(region_size)
{
}

std::expected<void, error::Error>
GMemory::Init()
{
    RVV_RETURN_IF_ERROR(AllocateRegion(GStack::G_BOTTOM, GStack::G_SIZE));
    return {};
}

void
GMemory::Release() noexcept
{
    regions_.clear();
}

std::expected<GMemory::GPointer, error::Error>
GMemory::Allocate(const GAddress g_address, const std::uint64_t size)
{
    if (size == 0 || size > config::G_ADDRESS_SPACE_SIZE - g_address)
    {
        return std::unexpected(error::Error::GMemoryRangeInvalid);
    }

    const auto g_end = std::uint64_t{g_address} + size;
    if (g_address < GStack::G_TOP && g_end > GStack::G_BOTTOM)
    {
        return std::unexpected(error::Error::GMemoryStackReserved);
    }

    return AllocateRegion(g_address, size);
}

std::expected<GMemory::GPointer, error::Error>
GMemory::AllocateRegion(const GAddress g_address, const std::uint64_t size)
{
    const auto g_end = std::uint64_t{g_address} + size;
    const auto next_region_it = regions_.lower_bound(g_address);
    if (next_region_it != regions_.end())
    {
        const auto& [g_next_start, next_region] = *next_region_it;
        if (g_next_start < g_end)
        {
            return std::unexpected(error::Error::GMemoryOverlap);
        }
    }

    if (next_region_it != regions_.begin())
    {
        const auto& [g_previous_start, previous_region] = *std::prev(next_region_it);
        if (std::uint64_t{g_previous_start} + previous_region.size > g_address)
        {
            return std::unexpected(error::Error::GMemoryOverlap);
        }
    }

    try
    {
        regions_.try_emplace(next_region_it, g_address, static_cast<std::size_t>(size));
        return At(g_address);
    }
    catch (const std::bad_alloc&)
    {
        return std::unexpected(error::Error::GMemoryAllocationFailed);
    }
}

std::expected<void, error::Error>
GMemory::Deallocate(const GAddress g_address)
{
    if (g_address >= GStack::G_BOTTOM && g_address < GStack::G_TOP)
    {
        return std::unexpected(error::Error::GMemoryStackReserved);
    }

    if (regions_.erase(g_address) == 0)
    {
        return std::unexpected(error::Error::GMemoryNotAllocated);
    }

    return {};
}

GMemory::GPointer
GMemory::At(const GAddress g_address) noexcept
{
    return GPointer{this, g_address};
}

GMemory::GStack
GMemory::GetStack() noexcept
{
    return GStack{*this};
}

std::expected<void, error::Error>
GMemory::Read(const GAddress g_address, const std::span<std::byte> destination) const
{
    if (destination.empty())
    {
        return {};
    }

    auto region_it = FindAllocatedRange(g_address, destination.size());
    if (region_it == regions_.end())
    {
        return std::unexpected(error::Error::GMemoryNotAllocated);
    }

    std::size_t copied = 0;
    while (copied < destination.size())
    {
        const auto& [g_region_start, region] = *region_it;

        const auto g_cursor = std::uint64_t{g_address} + copied;
        const auto offset = static_cast<std::size_t>(g_cursor - g_region_start);
        const auto bytes = std::span<const std::byte>{region.bytes.get(), region.size}.subspan(offset);
        const auto remaining = destination.subspan(copied);
        const auto size = std::min(remaining.size(), bytes.size());

        std::ranges::copy(bytes.first(size), remaining.begin());

        ++region_it;
        copied += size;
    }

    return {};
}

std::expected<void, error::Error>
GMemory::WriteFrom(const GAddress g_address, const std::size_t size, IGMemoryReader& reader)
{
    if (size == 0)
    {
        return {};
    }

    auto region_it = FindAllocatedRange(g_address, size);
    if (region_it == regions_.end())
    {
        return std::unexpected(error::Error::GMemoryNotAllocated);
    }

    std::size_t copied = 0;

    while (copied < size)
    {
        const auto& [g_region_start, region] = *region_it;

        const auto g_cursor = std::uint64_t{g_address} + copied;
        const auto offset = static_cast<std::size_t>(g_cursor - g_region_start);
        const auto bytes = std::span{region.bytes.get(), region.size}.subspan(offset);
        const auto chunk_size = std::min(size - copied, bytes.size());

        RVV_RETURN_IF_ERROR(reader.Read(bytes.first(chunk_size)));

        ++region_it;
        copied += chunk_size;
    }

    return {};
}

GMemory::Regions::const_iterator
GMemory::FindAllocatedRange(const GAddress g_address, const std::size_t size) const
{
    auto next_region_it = regions_.upper_bound(g_address);
    if (next_region_it == regions_.begin() || size > config::G_ADDRESS_SPACE_SIZE - g_address)
    {
        return regions_.end();
    }

    const auto first_region_it = std::prev(next_region_it);
    const auto& [g_first_start, first_region] = *first_region_it;
    auto g_end = std::uint64_t{g_first_start} + first_region.size;
    if (g_address >= g_end)
    {
        return regions_.end();
    }

    const auto g_requested_end = std::uint64_t{g_address} + size;
    while (g_end < g_requested_end)
    {
        if (next_region_it == regions_.end())
        {
            return regions_.end();
        }

        const auto& [g_next_start, next_region] = *next_region_it;
        if (g_next_start != g_end)
        {
            return regions_.end();
        }

        g_end += next_region.size;
        ++next_region_it;
    }

    return first_region_it;
}

} // namespace rvv::gmemory
