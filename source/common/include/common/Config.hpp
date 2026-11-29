#pragma once

#include <cstddef>
#include <cstdint>
#include <limits>

namespace rvv::config {

using GuestAddress = std::uint32_t;

inline constexpr std::size_t guest_page_size = 4096;
inline constexpr std::uint64_t guest_address_space_size =
    std::uint64_t{std::numeric_limits<GuestAddress>::max()} + 1;

} // namespace rvv::config
