/** Copyright (c) 2026, JSC Baikal Electronics. All rights reserved. */
#pragma once

#include <expected>
#include <iosfwd>
#include <string>
#include <string_view>

namespace rvv::cli {

class ArgParser {
public:
    struct Arguments {
        std::string elf_path;
        std::string guest_arguments;
    };

    static std::expected<Arguments, std::string_view> parse(int argc, const char* const argv[]);
    static void printHelp(std::ostream& output, const char* program);
};

} // namespace rvv::cli
