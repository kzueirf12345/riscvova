#pragma once

#include <cstdio>
#include <elf.h>
#include <expected>
#include <memory>
#include <string>
#include <vector>

#include <common/Error.hpp>

struct Elf;

namespace rvv::elf {

struct ElfImage {
    Elf32_Ehdr header;
    std::vector<Elf32_Phdr> load_segments;
};

class ElfLoader {
public:
    ~ElfLoader() = default;

    [[nodiscard]] std::expected<void, error::Error>
    Start(const std::string& path);
    [[nodiscard]] std::expected<ElfImage, error::Error>
    Load() const;
    [[nodiscard]] std::expected<void, error::Error>
    End() noexcept;

private:
    [[nodiscard]] std::expected<Elf32_Ehdr, error::Error>
    ParseEheader() const;
    [[nodiscard]] std::expected<std::vector<Elf32_Phdr>, error::Error>
    ParseLoadSegments() const;

    struct CloseFile {
        void operator()(std::FILE* file) const noexcept;
    };

    struct CloseElf {
        void operator()(Elf* elf) const noexcept;
    };

private:
    std::unique_ptr<std::FILE, CloseFile> file_;
    std::unique_ptr<Elf, CloseElf> elf_;
};

} // namespace rvv::elf
