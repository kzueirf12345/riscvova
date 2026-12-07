#pragma once

#include <cstddef>
#include <cstdint>
#include <expected>
#include <map>
#include <memory>
#include <span>

#include <common/Config.hpp>
#include <common/Error.hpp>
#include <g_memory/IGMemoryReader.hpp>

namespace rvv::gmemory {

class GMemory {
public:
    using GAddress = config::GAddress;

    class GPointer {
    public:
        [[nodiscard]] bool
        IsMapped(std::size_t size) const noexcept;

        [[nodiscard]] std::expected<void, error::Error>
        Read(std::span<std::byte> destination) const;

        [[nodiscard]] std::expected<void, error::Error>
        Write(std::span<const std::byte> source) const;

        [[nodiscard]] std::expected<void, error::Error>
        WriteFrom(std::size_t size, IGMemoryReader& reader) const;

    private:
        friend class GMemory;

        GPointer(GMemory* const memory, GAddress g_address) noexcept;

        GMemory* memory_;
        GAddress g_address_;
    };

    class GStack {
    public:
        [[nodiscard]] GAddress
        Bottom() const noexcept;

        [[nodiscard]] GAddress
        Top() const noexcept;

        [[nodiscard]] std::expected<void, error::Error>
        Read(GAddress g_address, std::span<std::byte> destination) const;

        [[nodiscard]] std::expected<void, error::Error>
        Write(GAddress g_address, std::span<const std::byte> source) const;

    private:
        friend class GMemory;

        explicit GStack(GMemory& g_memory) noexcept;

        [[nodiscard]] static bool
        Contains(GAddress g_address, std::size_t size) noexcept;

        static constexpr GAddress G_TOP = 0xfffffff0u;
        static constexpr GAddress G_SIZE = 16u * 1024u * 1024u;
        static constexpr GAddress G_BOTTOM = G_TOP - G_SIZE;

        GMemory& g_memory_;
    };

public:

    GMemory() = default;
    GMemory(const GMemory&) = delete;
    GMemory&
    operator=(const GMemory&) = delete;

    [[nodiscard]] std::expected<void, error::Error>
    Init();

    void
    Release() noexcept;

    [[nodiscard]] std::expected<GPointer, error::Error>
    Allocate(GAddress g_address, std::uint64_t size);

    [[nodiscard]] std::expected<void, error::Error>
    Deallocate(GAddress g_address);

    [[nodiscard]] GPointer
    At(GAddress g_address) noexcept;

    [[nodiscard]] GStack
    GetStack() noexcept;

private:

    [[nodiscard]] std::expected<GPointer, error::Error>
    AllocateRegion(GAddress g_address, std::uint64_t size);

    [[nodiscard]] std::expected<void, error::Error>
    Read(GAddress g_address, std::span<std::byte> destination) const;

    [[nodiscard]] std::expected<void, error::Error>
    WriteFrom(GAddress g_address, std::size_t size, IGMemoryReader& reader);

private:

    struct Region {
        explicit Region(std::size_t region_size);

        const std::unique_ptr<std::byte[]> bytes;
        const std::size_t size;
    };

    using Regions = std::map<GAddress, Region>;

    [[nodiscard]] Regions::const_iterator
    FindAllocatedRange(GAddress g_address, std::size_t size) const;

private:

    Regions regions_;
};

} // namespace rvv::gmemory
