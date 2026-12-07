#pragma once

#include <expected>
#include <iosfwd>
#include <string>
#include <vector>

#include <common/Error.hpp>

namespace rvv::cli {

class ArgParser {
public:
    struct Arguments {
        std::vector<std::string> g_argv;
    };

    static std::expected<Arguments, error::Error>
    parse(int argc, const char* const argv[]);
    static void
    printHelp(std::ostream& output, const char* program);
};

} // namespace rvv::cli
