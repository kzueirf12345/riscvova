#pragma once

#include <cstdint>
#include <limits>

#include <elf.h>

namespace rvv::config {

using GAddress = Elf32_Addr;

inline constexpr std::uint64_t G_ADDRESS_SPACE_SIZE =
    std::uint64_t{std::numeric_limits<GAddress>::max()} + 1;

} // namespace rvv::config
