#include <elf_loader/ElfLoader.hpp>

#include <cstdio>
#include <memory>

#include <libelf.h>

namespace rvv::elf {

std::expected<Elf32_Ehdr, error::Error> 
loadHeader(const std::string& path) 
{
    if (elf_version(EV_CURRENT) == EV_NONE) 
    {
        return std::unexpected(error::Error::ElfLibraryInitializationFailed);
    }

    const std::unique_ptr<std::FILE, int (*)(std::FILE*)> file(
        std::fopen(path.c_str(), "rb"), 
        std::fclose
    );

    if (!file) 
    {
        return std::unexpected(error::Error::FileOpenFailed);
    }

    const std::unique_ptr<Elf, decltype(&elf_end)> elf(
        elf_begin(fileno(file.get()), ELF_C_READ, nullptr), 
        elf_end
    );

    if (!elf || elf_kind(elf.get()) != ELF_K_ELF) {
        return std::unexpected(error::Error::InvalidElf);
    }

    const Elf32_Ehdr* const header = elf32_getehdr(elf.get());
    if (!header 
      || header->e_ident[EI_DATA] != ELFDATA2LSB
      || header->e_ident[EI_VERSION] != EV_CURRENT
      || header->e_version != EV_CURRENT
      || header->e_ehsize != sizeof(Elf32_Ehdr)
      || header->e_machine != EM_RISCV 
      || header->e_type != ET_EXEC
    ) {
        return std::unexpected(error::Error::InvalidElf);
    }

    return *header;
}

} // namespace rvv::elf
