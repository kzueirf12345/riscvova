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
    ReadInteger(std::size_t g_index) const noexcept;

    [[nodiscard]] std::expected<void, error::Error>
    WriteInteger(std::size_t g_index, config::GRegisterValue g_value) noexcept;

    [[nodiscard]] std::expected<config::GRegisterValue, error::Error>
    ReadFloat(std::size_t g_index) const noexcept;

    [[nodiscard]] std::expected<void, error::Error>
    WriteFloat(std::size_t g_index, config::GRegisterValue g_bits) noexcept;

    [[nodiscard]] std::expected<config::GRegisterValue, error::Error>
    ReadCSR(std::uint32_t g_address) const noexcept;

    [[nodiscard]] std::expected<void, error::Error>
    WriteCSR(std::uint32_t g_address, config::GRegisterValue g_value) noexcept;

    [[nodiscard]] config::GAddress
    GetPC() const noexcept;
    void
    SetPC(config::GAddress g_pc) noexcept;

private:
    std::array<config::GRegisterValue, config::G_REGISTER_COUNT> g_values_{};
    config::GAddress g_pc_ = 0;
    std::array<config::GRegisterValue, config::G_FLOAT_REGISTER_COUNT> g_float_bits_{};
    config::GRegisterValue g_fcsr_ = 0;
};

} // namespace rvv::gmemory
