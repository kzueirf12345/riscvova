#pragma once

#include <cstddef>
#include <expected>
#include <span>

#include <common/Config.hpp>
#include <common/Error.hpp>

namespace rvv::gmemory {
class GMemory;
class GRegisters;
}

namespace rvv::execution {

class GuestContext {
public:
    GuestContext(gmemory::GRegisters& g_registers, gmemory::GMemory& g_memory) noexcept;

    [[nodiscard]] config::GAddress
    GetPC() const noexcept;

    [[nodiscard]] std::expected<config::GRegisterValue, error::Error>
    ReadIntegerRegister(std::size_t g_index) const noexcept;

    [[nodiscard]] std::expected<void, error::Error>
    WriteIntegerRegister(std::size_t g_index, config::GRegisterValue g_value) noexcept;

    [[nodiscard]] std::expected<config::GRegisterValue, error::Error>
    ReadFloatRegister(std::size_t g_index) const noexcept;

    [[nodiscard]] std::expected<void, error::Error>
    WriteFloatRegister(std::size_t g_index, config::GRegisterValue g_bits) noexcept;

    [[nodiscard]] std::expected<config::GRegisterValue, error::Error>
    ReadCSR(std::uint32_t g_address) const noexcept;

    [[nodiscard]] std::expected<void, error::Error>
    WriteCSR(std::uint32_t g_address, config::GRegisterValue g_value) noexcept;

    [[nodiscard]] std::expected<void, error::Error>
    ReadMemory(config::GAddress g_address, std::span<std::byte> destination) const;

    [[nodiscard]] std::expected<void, error::Error>
    WriteMemory(config::GAddress g_address, std::span<const std::byte> source);

private:
    gmemory::GRegisters& g_registers_;
    gmemory::GMemory& g_memory_;
};

} // namespace rvv::execution
