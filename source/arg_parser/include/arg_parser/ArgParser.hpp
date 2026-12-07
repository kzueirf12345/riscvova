#pragma once

#include <expected>
#include <iosfwd>
#include <string>

#include <common/Error.hpp>

namespace rvv::cli {

class ArgParser {
public:
    struct Arguments {
        std::string elf_path;
        std::string g_arguments;
    };

    static std::expected<Arguments, error::Error>
    parse(int argc, const char* const argv[]);
    static void
    printHelp(std::ostream& output, const char* program);
};

} // namespace rvv::cli
