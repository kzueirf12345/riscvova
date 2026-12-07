#pragma once

#include <cstddef>
#include <expected>

#include <common/Config.hpp>
#include <common/Error.hpp>

namespace rvv::gmemory {
class GRegisters;
}

namespace rvv::execution {

class GuestContext {
public:
    explicit GuestContext(gmemory::GRegisters& g_registers) noexcept;

    [[nodiscard]] config::GAddress
    GetPC() const noexcept;

    [[nodiscard]] std::expected<config::GRegisterValue, error::Error>
    ReadRegister(std::size_t g_index) const noexcept;

    [[nodiscard]] std::expected<void, error::Error>
    WriteRegister(std::size_t g_index, config::GRegisterValue g_value) noexcept;

private:
    gmemory::GRegisters& g_registers_;
};

} // namespace rvv::execution
