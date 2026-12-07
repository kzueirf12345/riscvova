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

#define RVV_MAIN_CHECK_(result, expression, ...)                                                    \
    const auto result = (expression);                                                              \
    if (!(result))                                                                                 \
    {                                                                                              \
        ::rvv::error::ReportFailure(#expression, (result).error());                                \
        __VA_OPT__({ __VA_ARGS__ })                                                                \
        return EXIT_FAILURE;                                                                       \
    }

int
main(const int argc, char** const argv)
{
    const char* const program = argv[0];

    if (argc > 1 && std::string_view(argv[1]) == "--help")
    {
        rvv::cli::ArgParser::printHelp(std::cout, program);
        return EXIT_SUCCESS;
    }

    RVV_MAIN_CHECK_(args_exp,
        rvv::cli::ArgParser::parse(argc, argv),
        rvv::cli::ArgParser::printHelp(std::cerr, program);
    );
    const auto& arg = args_exp.value();

    rvv::plugins::PluginManager plugins;
    rvv::gmemory::GMemory g_memory;
    RVV_MAIN_CHECK_(memory_initialized, g_memory.Init());

    RVV_MAIN_CHECK_(g_entry_exp,
        LoadElf(arg.elf_path, g_memory),
        std::cerr << "ELF: " << arg.elf_path << '\n';
    );

    rvv::gmemory::GRegisters g_registers;
    g_registers.SetPC(*g_entry_exp);

    const auto g_stack = g_memory.GetStack();
    RVV_MAIN_CHECK_(stack_pointer_set,
        g_registers.Write(rvv::config::G_STACK_POINTER_REGISTER_INDEX, g_stack.Top())
    );

    RVV_MAIN_CHECK_(plugin_dir,  ResolvePluginDirectory());
    RVV_MAIN_CHECK_(loaded,      LoadPlugins(plugins, *plugin_dir));

    rvv::execution::GPU gpu(g_memory, g_registers, *plugins.GetDecoder());
    
    RVV_MAIN_CHECK_(result,
        gpu.Run(),
        std::cerr 
            << "ELF: " << arg.elf_path
            << " (PC 0x" << std::hex << g_registers.GetPC() << ")"
        << "\n";
    );

    return *result;
}

#undef RVV_MAIN_CHECK_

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
