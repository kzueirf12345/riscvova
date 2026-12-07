#include <g_memory/GMemory.hpp>

#include <algorithm>

namespace {

class BufferReader final : public rvv::gmemory::IGMemoryReader {
public:
    explicit BufferReader(const std::span<const std::byte> source) noexcept
        : remaining_(source)
    {}

    std::expected<void, rvv::error::Error>
    Read(const std::span<std::byte> destination) override
    {
        std::ranges::copy(remaining_.first(destination.size()), destination.begin());
        remaining_ = remaining_.subspan(destination.size());
        return {};
    }

private:
    std::span<const std::byte> remaining_;
};

} // namespace

namespace rvv::gmemory {

GMemory::GPointer::GPointer(GMemory* const memory, const GAddress g_address) noexcept
    : memory_(memory), g_address_(g_address)
{}

bool
GMemory::GPointer::IsMapped(const std::size_t size) const noexcept
{
    return size == 0 || memory_->FindAllocatedRange(g_address_, size) != memory_->regions_.end();
}

std::expected<void, error::Error>
GMemory::GPointer::Read(const std::span<std::byte> destination) const
{
    return memory_->Read(g_address_, destination);
}

std::expected<void, error::Error>
GMemory::GPointer::Write(const std::span<const std::byte> source) const
{
    BufferReader reader(source);
    return WriteFrom(source.size(), reader);
}

std::expected<void, error::Error>
GMemory::GPointer::WriteFrom(const std::size_t size, IGMemoryReader& reader) const
{
    return memory_->WriteFrom(g_address_, size, reader);
}

} // namespace rvv::gmemory
