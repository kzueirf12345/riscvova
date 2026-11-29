#pragma once

#include <elf.h>
#include <expected>
#include <span>

#include <common/Error.hpp>

struct Elf;

namespace rvv::elf {

class ElfParser {
public:
    [[nodiscard]] static std::expected<Elf32_Ehdr, error::Error>
    ParseEheader(Elf& elf);

    [[nodiscard]] static std::expected<std::span<const Elf32_Phdr>, error::Error>
    ParseProgramHeaders(Elf& elf);
};

} // namespace rvv::elf
