#pragma once

#include <cstdint>

namespace rvv::isa {

template <typename InstructionId>
struct Encoding {
    InstructionId id;
    std::uint32_t mask;
    std::uint32_t match;
};

} // namespace rvv::isa
