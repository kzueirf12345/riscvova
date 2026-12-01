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
    }

    return "Unknown error";
}

} // namespace rvv::error
