#include <elf_loader/ElfLoader.hpp>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <ranges>
#include <span>
#include <utility>

#include <libelf.h>
#include <sys/stat.h>

#include <g_memory/GMemory.hpp>

namespace {

[[nodiscard]] auto FilterLoadSegments(const std::span<const Elf32_Phdr> program_headers)
{
    // TODO: Handle other segment types
    return program_headers | std::views::filter([](const Elf32_Phdr& segment) {
        return segment.p_type == PT_LOAD;
    });
}

class FileReader final : public rvv::memory::GMemoryReader {
public:
    explicit FileReader(std::FILE* const file) noexcept
        : file_(file)
    {}

    std::expected<void, rvv::error::Error>
    Read(const std::span<std::byte> destination) override
    {
        if (std::fread(destination.data(), sizeof(std::byte), destination.size(), file_)
            != destination.size())
        {
            return std::unexpected(rvv::error::Error::FileReadFailed);
        }
        return {};
    }

private:
    std::FILE* const file_;
};

} // namespace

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

std::expected<config::GAddress, error::Error>
ElfLoader::Load(memory::GMemory& g_memory) const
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

    const auto program_headers = ParseProgramHeaders();
    if (!program_headers)
    {
        return std::unexpected(program_headers.error());
    }

    auto load_segments = FilterLoadSegments(*program_headers);
    if (load_segments.empty())
    {
        return std::unexpected(error::Error::InvalidElf);
    }

    const auto loaded = LoadSegments(g_memory, load_segments);
    if (!loaded)
    {
        return std::unexpected(loaded.error());
    }

    return header->e_entry;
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

std::expected<std::span<const Elf32_Phdr>, error::Error>
ElfLoader::ParseProgramHeaders() const
{
    std::size_t pheaders_cnt = 0;
    if (elf_getphdrnum(elf_.get(), &pheaders_cnt) != 0)
    {
        return std::unexpected(error::Error::InvalidElf);
    }

    const Elf32_Phdr* const pheaders = elf32_getphdr(elf_.get());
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

std::expected<void, error::Error>
ElfLoader::LoadSegments(memory::GMemory& g_memory,
                        std::ranges::forward_range auto& load_segments) const
{
    const auto first_segment_it = std::ranges::begin(load_segments);
    const auto end_segment_it = std::ranges::end(load_segments);

    struct stat file_info {};
    if (fstat(fileno(file_.get()), &file_info) != 0 || file_info.st_size < 0)
    {
        return std::unexpected(error::Error::FileReadFailed);
    }
    const auto file_size = static_cast<std::uint64_t>(file_info.st_size);

    if (std::ranges::any_of(load_segments,
            [file_size] (const Elf32_Phdr& segment) {
                const auto file_end = std::uint64_t{segment.p_offset} + segment.p_filesz;
                return segment.p_filesz > segment.p_memsz
                    || (segment.p_filesz != 0 && file_end > file_size);
            }
        )
    ) {
        return std::unexpected(error::Error::InvalidElf);
    }

    for (auto segment_it = first_segment_it; segment_it != end_segment_it; ++segment_it)
    {
        const auto loaded = LoadSegment(g_memory, *segment_it);
        if (!loaded)
        {
            for (const auto& dealloc_segment : std::ranges::subrange(first_segment_it, segment_it))
            {
                if (dealloc_segment.p_memsz != 0)
                {
                    [[maybe_unused]] const auto dealloc_error =
                        g_memory.Deallocate(dealloc_segment.p_vaddr);
                }
            }
            return std::unexpected(loaded.error());
        }
    }

    return {};
}

std::expected<void, error::Error>
ElfLoader::LoadSegment(memory::GMemory& g_memory, const Elf32_Phdr& segment) const
{
    if (segment.p_memsz == 0)
    {
        return {};
    }

    const auto g_pointer = g_memory.Allocate(segment.p_vaddr, segment.p_memsz);
    if (!g_pointer)
    {
        return std::unexpected(g_pointer.error());
    }

    if (segment.p_filesz == 0)
    {
        return {};
    }

    std::FILE* const file = file_.get();
    if (fseeko(file, static_cast<off_t>(segment.p_offset), SEEK_SET) != 0)
    {
        [[maybe_unused]] const auto dealloc_error = g_memory.Deallocate(segment.p_vaddr);
        return std::unexpected(error::Error::FileReadFailed);
    }

    FileReader reader(file);
    const auto loaded = g_pointer->WriteFrom(segment.p_filesz, reader);
    if (!loaded)
    {
        [[maybe_unused]] const auto dealloc_error = g_memory.Deallocate(segment.p_vaddr);
        return std::unexpected(loaded.error());
    }

    return {};
}

} // namespace rvv::elf
