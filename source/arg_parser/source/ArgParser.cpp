#include <arg_parser/ArgParser.hpp>

#include <new>
#include <ostream>

namespace rvv::cli {

std::expected<ArgParser::Arguments, error::Error>
ArgParser::parse(const int argc, const char* const* const argv) try
{
    if (argc < 2 || argv[1][0] == '\0') {
        return std::unexpected(error::Error::MissingElfPath);
    }

    return Arguments{std::vector<std::string>(argv + 1, argv + argc)};
}
catch (const std::bad_alloc&)
{
    return std::unexpected(error::Error::OutOfMemory);
}

void
ArgParser::printHelp(std::ostream& output, const char* const program)
{
    output << "Usage: " << program << " <elf> [guest arguments...]\n"
           << "       " << program << " --help\n";
}

} // namespace rvv::cli
