#pragma once

#include <cstddef>
#include <cstdint>
#include <expected>
#include <map>
#include <span>
#include <vector>

#include <common/Config.hpp>
#include <common/Error.hpp>

namespace rvv::memory {

class GMemory {
public:
    using GAddress = config::GAddress;

    class GPointer {
    public:
        [[nodiscard]] std::expected<void, error::Error>
        Read(std::span<std::byte> destination) const;

        [[nodiscard]] std::expected<void, error::Error>
        Write(std::span<const std::byte> source) const;

    private:
        friend class GMemory;

        GPointer(GMemory* const memory, GAddress g_address) noexcept;

        GMemory* memory_;
        GAddress g_address_;
    };

public:

    GMemory() = default;
    GMemory(const GMemory&) = delete;
    GMemory& operator=(const GMemory&) = delete;

    [[nodiscard]] std::expected<GPointer, error::Error>
    Allocate(GAddress g_address, std::uint64_t size);

    [[nodiscard]] std::expected<void, error::Error>
    Deallocate(GAddress g_address);

    [[nodiscard]] GPointer
    At(GAddress g_address) noexcept;

private:

    [[nodiscard]] std::expected<void, error::Error>
    Read(GAddress g_address, std::span<std::byte> destination) const;

    [[nodiscard]] std::expected<void, error::Error>
    Write(GAddress g_address, std::span<const std::byte> source);

    using Regions = std::map<GAddress, std::vector<std::byte>>;

    [[nodiscard]] Regions::const_iterator
    FindAllocatedRange(GAddress g_address, std::size_t size) const;

private:

    Regions regions_;
};

} // namespace rvv::memory
