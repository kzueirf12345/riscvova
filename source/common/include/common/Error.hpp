#pragma once

#include <string_view>

namespace rvv::error {

enum class Error {
    FileOpenFailed,
    InvalidElf,
    UnsupportedInstruction,
    ElfLibraryInitializationFailed,
    FileReadFailed,
    FileCloseFailed,
    ElfLoaderAlreadyStarted,
    ElfLoaderNotStarted,
    GMemoryRangeInvalid,
    GMemoryNotAllocated,
    GMemoryOverlap,
    GMemoryAllocationFailed,
    GRegisterIndexInvalid,
    GInstructionAddressInvalid,
};

[[nodiscard]] std::string_view 
to_string(Error error) noexcept;

} // namespace rvv::error
