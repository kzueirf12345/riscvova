#include <cstdlib>
#include <expected>
#include <ios>
#include <iostream>
#include <string>
#include <string_view>

#include <arg_parser/ArgParser.hpp>
#include <common/Config.hpp>
#include <common/Error.hpp>
#include <common/ErrorHandling.hpp>
#include <elf_loader/ElfLoader.hpp>
#include <g_memory/GMemory.hpp>
#include <g_memory/GRegisters.hpp>
#include <gpu/GPU.hpp>

namespace {

[[nodiscard]] std::expected<rvv::config::GAddress, rvv::error::Error>
LoadElf(const std::string& path, rvv::gmemory::GMemory& g_memory);

} // namespace

int
main(const int argc, char** const argv)
{
    const char* const program = argc > 0 ? argv[0] : "riscvova";

    if (argc > 1 && std::string_view(argv[1]) == "--help")
    {
        rvv::cli::ArgParser::printHelp(std::cout, program);
        return EXIT_SUCCESS;
    }

    const auto args_exp = rvv::cli::ArgParser::parse(argc, argv);
    if (!args_exp)
    {
        std::cerr << rvv::error::to_string(args_exp.error()) << '\n';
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

    rvv::gmemory::GRegisters g_registers;
    g_registers.SetPC(*g_entry_exp);

    rvv::execution::GPU gpu(g_memory, g_registers);
    const auto result = gpu.Run();
    if (!result)
    {
        std::cerr << arg.elf_path << ": " << rvv::error::to_string(result.error())
                  << " (PC 0x" << std::hex << g_registers.GetPC() << ")\n";
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

namespace {

std::expected<rvv::config::GAddress, rvv::error::Error>
LoadElf(const std::string& path, rvv::gmemory::GMemory& g_memory)
{
    rvv::elf::ElfLoader loader;
    RVV_RETURN_IF_ERROR(loader.Start(path));

    RVV_ASSIGN_OR_RETURN(const auto g_entry, loader.Load(g_memory));

    RVV_RETURN_IF_ERROR(loader.End());

    return g_entry;
}

} // namespace
