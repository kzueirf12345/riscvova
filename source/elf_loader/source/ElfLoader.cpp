#include <elf_loader/ElfLoader.hpp>

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <span>
#include <utility>

#include <libelf.h>

namespace rvv::elf {

void ElfLoader::CloseFile::operator()(std::FILE* const file) const noexcept
{
    static_cast<void>(std::fclose(file));
}

void ElfLoader::CloseElf::operator()(Elf* const elf) const noexcept
{
    static_cast<void>(elf_end(elf));
}

std::expected<void, error::Error>
ElfLoader::Start(const std::string& path)
{
    if (elf_)
    {
        return std::unexpected(error::Error::ElfLoaderAlreadyStarted);
    }

    if (elf_version(EV_CURRENT) == EV_NONE)
    {
        return std::unexpected(error::Error::ElfLibraryInitializationFailed);
    }

    std::unique_ptr<std::FILE, CloseFile> file(std::fopen(path.c_str(), "rb"));
    if (!file)
    {
        return std::unexpected(error::Error::FileOpenFailed);
    }

    std::unique_ptr<Elf, CloseElf> elf(elf_begin(fileno(file.get()), ELF_C_READ, nullptr));
    if (!elf)
    {
        return std::unexpected(error::Error::InvalidElf);
    }

    file_ = std::move(file);
    elf_ = std::move(elf);

    return {};
}

std::expected<ElfImage, error::Error>
ElfLoader::Load() const
{
    if (!elf_)
    {
        return std::unexpected(error::Error::ElfLoaderNotStarted);
    }

    const auto header = ParseEheader();
    if (!header)
    {
        return std::unexpected(header.error());
    }

    auto segments = ParseLoadSegments();
    if (!segments)
    {
        return std::unexpected(segments.error());
    }

    return ElfImage{*header, std::move(*segments)};
}

std::expected<void, error::Error>
ElfLoader::End() noexcept
{
    elf_.reset();

    if (file_ && std::fclose(file_.release()) != 0)
    {
        return std::unexpected(error::Error::FileCloseFailed);
    }

    return {};
}

std::expected<Elf32_Ehdr, error::Error>
ElfLoader::ParseEheader() const
{
    if (elf_kind(elf_.get()) != ELF_K_ELF)
    {
        return std::unexpected(error::Error::InvalidElf);
    }

    const Elf32_Ehdr* const header = elf32_getehdr(elf_.get());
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

std::expected<std::vector<Elf32_Phdr>, error::Error>
ElfLoader::ParseLoadSegments() const
{
    std::size_t pheaders_cnt = 0;
    if (elf_getphdrnum(elf_.get(), &pheaders_cnt) != 0 && pheaders_cnt == 0)
    {
        return std::unexpected(error::Error::InvalidElf);
    }

    const Elf32_Phdr* const pheaders = elf32_getphdr(elf_.get());
    if (!pheaders)
    {
        return std::unexpected(error::Error::InvalidElf);
    }

    std::vector<Elf32_Phdr> load_segments;

    // TODO: Handle other segment types
    std::ranges::copy_if(
        std::span{pheaders, pheaders_cnt},
        std::back_inserter(load_segments),
        [](const Elf32_Phdr& segment) {
            return segment.p_type == PT_LOAD;
        }
    );

    if (load_segments.empty()) {
        return std::unexpected(error::Error::InvalidElf);
    }

    return load_segments;
}

} // namespace rvv::elf
