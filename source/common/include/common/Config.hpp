#pragma once

#include <cstddef>
#include <cstdint>
#include <limits>

#include <elf.h>

namespace rvv::config {

using GAddress = Elf32_Addr;
using GRegisterValue = std::uint32_t;
using InstructionRaw = std::uint32_t;

inline constexpr std::uint64_t G_ADDRESS_SPACE_SIZE =
    std::uint64_t{std::numeric_limits<GAddress>::max()} + 1;

inline constexpr std::size_t G_REGISTER_COUNT = 32;
inline constexpr std::size_t G_ZERO_REGISTER_INDEX = 0;
inline constexpr std::size_t G_STACK_POINTER_REGISTER_INDEX = 2;
inline constexpr GAddress G_STACK_ALIGNMENT = 16;

inline constexpr std::size_t G_INSTRUCTION_SIZE = sizeof(InstructionRaw);

} // namespace rvv::config
