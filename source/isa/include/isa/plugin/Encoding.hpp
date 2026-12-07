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

struct MaskMatch {
    std::uint32_t mask;
    std::uint32_t match;
};

struct Encoding {
    // IDs are local to the plugin.
    std::uint32_t id;
    MaskMatch mask_match;
    InstructionFormat format;
};

} // namespace rvv::isa
