#include <cstdlib>
#include <expected>
#include <filesystem>
#include <ios>
#include <iostream>
#include <string>
#include <string_view>
#include <system_error>

#include <arg_parser/ArgParser.hpp>
#include <common/Config.hpp>
#include <common/Error.hpp>
#include <common/ErrorHandling.hpp>
#include <elf_loader/ElfLoader.hpp>
#include <g_memory/GMemory.hpp>
#include <g_memory/GRegisters.hpp>
#include <gpu/GPU.hpp>
#include <plugin_manager/PluginManager.hpp>

namespace {

[[nodiscard]] std::expected<rvv::config::GAddress, rvv::error::Error>
LoadElf(const std::string& path, rvv::gmemory::GMemory& g_memory);

[[nodiscard]] std::expected<std::filesystem::path, rvv::error::Error>
ResolvePluginDirectory();

[[nodiscard]] std::expected<void, rvv::error::Error>
LoadPlugins(rvv::plugins::PluginManager& manager, const std::filesystem::path& directory);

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

    rvv::plugins::PluginManager plugins;
    rvv::gmemory::GMemory g_memory;
    const auto g_entry_exp = LoadElf(arg.elf_path, g_memory);
    if (!g_entry_exp)
    {
        std::cerr << arg.elf_path << ": " << rvv::error::to_string(g_entry_exp.error()) << '\n';
        return EXIT_FAILURE;
    }

    rvv::gmemory::GRegisters g_registers;
    g_registers.SetPC(*g_entry_exp);

    const auto plugin_dir = ResolvePluginDirectory();
    if (!plugin_dir)
    {
        return EXIT_FAILURE;
    }

    const auto loaded = LoadPlugins(plugins, *plugin_dir);
    if (!loaded)
    {
        return EXIT_FAILURE;
    }

    rvv::execution::GPU gpu(g_memory, g_registers, *plugins.GetDecoder());
    const auto result = gpu.Run();
    if (!result)
    {
        std::cerr << arg.elf_path << ": " << rvv::error::to_string(result.error())
                  << " (PC 0x" << std::hex << g_registers.GetPC() << ")\n";
        return EXIT_FAILURE;
    }

    return *result;
}

namespace {

std::expected<void, rvv::error::Error>
LoadPlugins(rvv::plugins::PluginManager& manager, const std::filesystem::path& directory)
{
    RVV_RETURN_IF_ERROR(manager.StartLoading());
    RVV_RETURN_IF_ERROR(manager.LoadDirectory(directory));
    RVV_RETURN_IF_ERROR(manager.EndLoading());
    return {};
}

std::expected<std::filesystem::path, rvv::error::Error>
ResolvePluginDirectory()
{
    if (const char* const configured_dir = std::getenv("RISCVOVA_PLUGIN_DIR"))
    {
        return std::filesystem::path(configured_dir);
    }

    std::error_code error;
    const auto executable = std::filesystem::read_symlink("/proc/self/exe", error);
    if (error)
    {
        return rvv::error::ReportFailure(
            "locate the interpreter executable", rvv::error::Error::ExecutablePathReadFailed, error.message()
        );
    }
    return executable.parent_path() / "plugins";
}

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
