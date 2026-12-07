#include <g_memory/GMemory.hpp>

namespace rvv::gmemory {

GMemory::GPointer::GPointer(GMemory* const memory, const GAddress g_address) noexcept
    : memory_(memory), g_address_(g_address)
{}

std::expected<void, error::Error>
GMemory::GPointer::Read(const std::span<std::byte> destination) const
{
    return memory_->Read(g_address_, destination);
}

std::expected<void, error::Error>
GMemory::GPointer::WriteFrom(const std::size_t size, IGMemoryReader& reader) const
{
    return memory_->WriteFrom(g_address_, size, reader);
}

} // namespace rvv::gmemory
