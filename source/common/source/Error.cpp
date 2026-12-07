#include <common/ErrorHandling.hpp>

#include <iostream>

namespace rvv::error {

std::string_view
to_string(const Error error) noexcept
{
    switch (error) {
    case Error::FileOpenFailed:
        return "Could not open the file";
    case Error::InvalidElf:
        return "Invalid ELF file";
    case Error::UnsupportedInstruction:
        return "Unsupported instruction";
    case Error::ElfLibraryInitializationFailed:
        return "Could not initialize libelf";
    case Error::FileReadFailed:
        return "Could not read the file";
    case Error::FileCloseFailed:
        return "Could not close the file";
    case Error::ElfLoaderAlreadyStarted:
        return "ELF loader is already started";
    case Error::ElfLoaderNotStarted:
        return "ELF loader is not started";
    case Error::GMemoryRangeInvalid:
        return "Invalid guest memory range";
    case Error::GMemoryNotAllocated:
        return "Guest memory range is not allocated";
    case Error::GMemoryOverlap:
        return "Guest memory range overlaps an existing allocation";
    case Error::GMemoryAllocationFailed:
        return "Could not allocate guest memory";
    case Error::GRegisterIndexInvalid:
        return "Invalid guest register index";
    case Error::GInstructionAddressInvalid:
        return "Guest instruction address is not aligned";
    case Error::UnsupportedSystemCall:
        return "Unsupported guest system call";
    case Error::MissingElfPath:
        return "Missing ELF path";
    case Error::OutOfMemory:
        return "Out of memory";
    case Error::PluginLimitExceeded:
        return "Instruction plugin limit exceeded";
    case Error::PluginManagerAlreadyStarted:
        return "Plugin manager is already started";
    case Error::PluginLoadingNotActive:
        return "Plugin loading is not active";
    case Error::NoInstructionPlugins:
        return "No instruction plugins found";
    case Error::PluginPathInvalid:
        return "Could not prepare plugin path";
    case Error::PluginDirectoryScanFailed:
        return "Could not scan plugin directory";
    case Error::PluginLibraryOpenFailed:
        return "Could not open plugin library";
    case Error::PluginFactoryMissing:
        return "Could not find plugin decoder factory";
    case Error::PluginDecoderCreationFailed:
        return "Could not create instruction decoder";
    case Error::PluginEncodingsMissing:
        return "Plugin decoder must provide instruction encodings";
    case Error::PluginEncodingsOverlap:
        return "Overlapping instruction encodings";
    case Error::ExecutablePathReadFailed:
        return "Could not read the interpreter executable path";
    case Error::GuestBreakpoint:
        return "Guest breakpoint";
    case Error::GMemoryStackReserved:
        return "Guest memory range is reserved for the stack";
    case Error::GuestStackArgumentsTooLarge:
        return "Guest arguments exceed the initial stack capacity";
    case Error::UnsupportedCSR:
        return "Unsupported guest CSR";
    case Error::UnsupportedFloatRoundingMode:
        return "Unsupported guest floating-point rounding mode";
    case Error::HostFloatEnvironmentUnavailable:
        return "Could not configure the host floating-point environment";
    }

    return "Unknown error";
}

std::unexpected<Error>
ReportFailure(
    const Error code, const std::string_view detail, const std::source_location location
) noexcept
{
    try
    {
        auto file = std::string_view(location.file_name());
        if (const auto slash = file.find_last_of("/\\"); slash != std::string_view::npos)
        {
            file.remove_prefix(slash + 1);
        }
        std::cerr << "Can't " << location.function_name() << " [" << file << ':' << location.line()
                  << "]. Error: " << to_string(code);
        if (!detail.empty())
        {
            std::cerr << ": " << detail;
        }
        std::cerr << '\n';
    }
    catch (...)
    {
        // A failed diagnostic must still allow cleanup and error propagation.
    }

    return std::unexpected(code);
}

} // namespace rvv::error
