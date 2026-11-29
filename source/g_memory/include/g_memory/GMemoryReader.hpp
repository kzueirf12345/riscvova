#pragma once

#include <cstddef>
#include <expected>
#include <span>

#include <common/Error.hpp>

namespace rvv::memory {

class GMemoryReader {
public:
    virtual ~GMemoryReader() = default;

    [[nodiscard]] virtual std::expected<void, error::Error>
    Read(std::span<std::byte> destination) = 0;
};

} // namespace rvv::memory
