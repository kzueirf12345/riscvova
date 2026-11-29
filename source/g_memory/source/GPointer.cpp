#include <g_memory/GMemory.hpp>

namespace rvv::memory {

GMemory::GPointer::GPointer(GMemory* const memory, const GAddress g_address) noexcept
    : memory_(memory), g_address_(g_address)
{}

std::expected<void, error::Error>
GMemory::GPointer::Read(const std::span<std::byte> destination) const
{
    return memory_->Read(g_address_, destination);
}

std::expected<void, error::Error>
GMemory::GPointer::Write(const std::span<const std::byte> source) const
{
    return memory_->Write(g_address_, source);
}

} // namespace rvv::memory
