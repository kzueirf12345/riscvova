#include <cstdlib>
#include <iostream>
#include <string_view>

#include <arg_parser/ArgParser.hpp>
#include <common/Error.hpp>
#include <elf_loader/ElfLoader.hpp>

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

    rvv::elf::ElfLoader loader;
    const auto started = loader.Start(arg.elf_path);
    if (!started)
    {
        std::cerr << arg.elf_path << ": " << rvv::error::to_string(started.error()) << '\n';
        return EXIT_FAILURE;
    }

    const auto image = loader.Load();
    if (!image)
    {
        std::cerr << arg.elf_path << ": " << rvv::error::to_string(image.error()) << '\n';
        return EXIT_FAILURE;
    }

    const auto ended = loader.End();
    if (!ended)
    {
        std::cerr << arg.elf_path << ": " << rvv::error::to_string(ended.error()) << '\n';
        return EXIT_FAILURE;
    }

    // TODO: Copy the PT_LOAD bytes into guest memory and zero-fill each segment's tail.
    return EXIT_SUCCESS;
}
