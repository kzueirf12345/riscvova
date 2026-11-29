/** Copyright (c) 2026, JSC Baikal Electronics. All rights reserved. */
#include <arg_parser/ArgParser.hpp>

#include <ostream>

namespace rvv::cli {

std::expected<ArgParser::Arguments, std::string_view>
ArgParser::parse(int argc, const char* const argv[]) {
    if (argc < 2 || argv[1][0] == '\0') {
        return std::unexpected(std::string_view{"Missing ELF path"});
    }

    Arguments result{argv[1], {}};
    for (int i = 2; i < argc; ++i) {
        if (i > 2) {
            result.guest_arguments += ' ';
        }
        result.guest_arguments += argv[i];
    }
    return result;
}

void ArgParser::printHelp(std::ostream& output, const char* program) {
    output << "Usage: " << program << " <elf> [guest arguments...]\n"
           << "       " << program << " --help\n";
}

} // namespace rvv::cli
