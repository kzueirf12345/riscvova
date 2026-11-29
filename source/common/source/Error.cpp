#include <common/Error.hpp>

namespace rvv::error {

std::string_view 
to_string(const Error error) noexcept {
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
    }

    return "Unknown error";
}

} // namespace rvv::error
