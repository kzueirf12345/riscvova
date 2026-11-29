#include <elf_parser/ElfParser.hpp>

#include <cstddef>

#include <libelf.h>

namespace rvv::elf {

std::expected<Elf32_Ehdr, error::Error>
ElfParser::ParseEheader(Elf& elf)
{
    if (elf_kind(&elf) != ELF_K_ELF)
    {
        return std::unexpected(error::Error::InvalidElf);
    }

    const Elf32_Ehdr* const header = elf32_getehdr(&elf);
    if (!header
        || header->e_ident[EI_DATA] != ELFDATA2LSB
        || header->e_ident[EI_VERSION] != EV_CURRENT
        || header->e_version != EV_CURRENT
        || header->e_ehsize != sizeof(Elf32_Ehdr)
        || header->e_machine != EM_RISCV
        || header->e_type != ET_EXEC)
    {
        return std::unexpected(error::Error::InvalidElf);
    }

    return *header;
}

std::expected<std::span<const Elf32_Phdr>, error::Error>
ElfParser::ParseProgramHeaders(Elf& elf)
{
    std::size_t pheaders_cnt = 0;
    if (elf_getphdrnum(&elf, &pheaders_cnt) != 0)
    {
        return std::unexpected(error::Error::InvalidElf);
    }

    const Elf32_Phdr* const pheaders = elf32_getphdr(&elf);
    if (!pheaders)
    {
        return std::unexpected(error::Error::InvalidElf);
    }

    const std::span program_headers{pheaders, pheaders_cnt};
    if (program_headers.empty())
    {
        return std::unexpected(error::Error::InvalidElf);
    }
    return program_headers;
}

} // namespace rvv::elf
