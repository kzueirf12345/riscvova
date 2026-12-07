#pragma once

#include <array>
#include <cstddef>
#include <expected>

#include <common/Config.hpp>
#include <common/Error.hpp>

namespace rvv::gmemory {

class GRegisters {
public:
    [[nodiscard]] std::expected<config::GRegisterValue, error::Error>
    Read(std::size_t g_index) const noexcept;

    [[nodiscard]] std::expected<void, error::Error>
    Write(std::size_t g_index, config::GRegisterValue g_value) noexcept;

    [[nodiscard]] config::GAddress
    GetPC() const noexcept;
    void
    SetPC(config::GAddress g_pc) noexcept;

private:
    std::array<config::GRegisterValue, config::G_REGISTER_COUNT> g_values_{};
    config::GAddress g_pc_ = 0;
};

} // namespace rvv::gmemory
