#pragma once

#include <cstdio>
#include <elf.h>
#include <expected>
#include <memory>
#include <ranges>
#include <string>

#include <common/Config.hpp>
#include <common/Error.hpp>

struct Elf;

namespace rvv::gmemory {
class GMemory;
}

namespace rvv::elf {

class ElfLoader {
public:
    ~ElfLoader() = default;

    [[nodiscard]] std::expected<void, error::Error>
    Start(const std::string& path);
    [[nodiscard]] std::expected<config::GAddress, error::Error>
    Load(gmemory::GMemory& g_memory) const;
    [[nodiscard]] std::expected<void, error::Error>
    End() noexcept;

private:
    [[nodiscard]] std::expected<void, error::Error>
    LoadSegments(gmemory::GMemory& g_memory, std::ranges::forward_range auto& load_segments) const;
    [[nodiscard]] std::expected<void, error::Error>
    LoadSegment(gmemory::GMemory& g_memory, const Elf32_Phdr& segment) const;

    struct CloseFile {
        void
        operator()(std::FILE* file) const noexcept;
    };

    struct CloseElf {
        void
        operator()(Elf* elf) const noexcept;
    };

private:
    std::unique_ptr<std::FILE, CloseFile> file_;
    std::unique_ptr<Elf, CloseElf> elf_;
};

} // namespace rvv::elf
