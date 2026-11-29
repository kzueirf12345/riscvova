#pragma once

#include <cstddef>
#include <expected>
#include <span>

#include <common/Error.hpp>

namespace rvv::gmemory {

class GMemoryReader {
public:
    virtual ~GMemoryReader() = default;

    [[nodiscard]] virtual std::expected<void, error::Error>
    Read(std::span<std::byte> destination) = 0;
};

} // namespace rvv::gmemory
