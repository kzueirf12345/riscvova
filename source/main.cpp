#include <cstdlib>
#include <expected>
#include <iostream>
#include <string>
#include <string_view>

#include <arg_parser/ArgParser.hpp>
#include <common/Config.hpp>
#include <common/Error.hpp>
#include <elf_loader/ElfLoader.hpp>
#include <g_memory/GMemory.hpp>

namespace {

[[nodiscard]] std::expected<rvv::config::GAddress, rvv::error::Error>
LoadElf(const std::string& path, rvv::gmemory::GMemory& g_memory);

} // namespace

int main(const int argc, char** const argv) {
    const char* const program = argc > 0 ? argv[0] : "riscvova";

    if (argc > 1 && std::string_view(argv[1]) == "--help")
    {
        rvv::cli::ArgParser::printHelp(std::cout, program);
        return EXIT_SUCCESS;
    }

    const auto args_exp = rvv::cli::ArgParser::parse(argc, argv);
    if (!args_exp)
    {
        std::cerr << args_exp.error() << '\n';
        rvv::cli::ArgParser::printHelp(std::cerr, program);
        return EXIT_FAILURE;
    }
    const auto& arg = args_exp.value();

    rvv::gmemory::GMemory g_memory;
    const auto g_entry_exp = LoadElf(arg.elf_path, g_memory);
    if (!g_entry_exp)
    {
        std::cerr << arg.elf_path << ": " << rvv::error::to_string(g_entry_exp.error()) << '\n';
        return EXIT_FAILURE;
    }

    // TODO: Start execution at *g_entry_exp.
    return EXIT_SUCCESS;
}

namespace {

std::expected<rvv::config::GAddress, rvv::error::Error>
LoadElf(const std::string& path, rvv::gmemory::GMemory& g_memory)
{
    rvv::elf::ElfLoader loader;
    const auto started = loader.Start(path);
    if (!started)
    {
        return std::unexpected(started.error());
    }

    const auto g_entry_exp = loader.Load(g_memory);
    if (!g_entry_exp)
    {
        return std::unexpected(g_entry_exp.error());
    }

    const auto ended = loader.End();
    if (!ended)
    {
        return std::unexpected(ended.error());
    }

    return *g_entry_exp;
}

} // namespace
