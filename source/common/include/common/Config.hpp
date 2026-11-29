#pragma once

#include <cstdint>
#include <limits>

namespace rvv::config {

using GAddress = std::uint32_t;

inline constexpr std::uint64_t G_ADDRESS_SPACE_SIZE =
    std::uint64_t{std::numeric_limits<GAddress>::max()} + 1;

} // namespace rvv::config
