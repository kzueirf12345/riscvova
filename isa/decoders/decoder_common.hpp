#pragma once

#include <cstdint>

namespace rvv::isa {

enum class InstructionFormat : std::uint8_t {
    R,
    R4,
    I,
    S,
    B,
    U,
    J,
};

template <typename InstructionId>
struct Encoding {
    InstructionId id;
    std::uint32_t mask;
    std::uint32_t match;
    InstructionFormat format;
};

} // namespace rvv::isa
