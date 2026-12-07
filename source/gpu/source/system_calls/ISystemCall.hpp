#pragma once

#include <cstddef>
#include <cstdint>
#include <expected>
#include <optional>

#include <common/Config.hpp>
#include <common/Error.hpp>

namespace rvv::gmemory {
class GMemory;
class GRegisters;
}

namespace rvv::execution {

enum class SystemCallNumber : config::GRegisterValue {
    Read = 63,
    Write = 64,
    Exit = 93,
};

struct SystemCallResult {
    std::optional<int> exit_status;
};

class ISystemCall {
public:
    virtual ~ISystemCall();

    [[nodiscard]] virtual SystemCallNumber
    Number() const noexcept = 0;
    [[nodiscard]] virtual std::expected<SystemCallResult, error::Error>
    Handle(gmemory::GMemory& g_memory, gmemory::GRegisters& g_registers) const = 0;

protected:
    [[nodiscard]] static std::expected<config::GRegisterValue, error::Error>
    ReadArgument(const gmemory::GRegisters& g_registers, std::size_t argument_index) noexcept;

    [[nodiscard]] static std::expected<SystemCallResult, error::Error>
    WriteResult(gmemory::GRegisters& g_registers, std::int32_t g_result);

    static constexpr std::size_t IO_BUFFER_SIZE = 64 * 1024;

private:
    static constexpr std::size_t G_FIRST_ARGUMENT_REGISTER_INDEX = 10;
    static constexpr std::size_t G_ARGUMENT_REGISTER_COUNT = 6;
};

} // namespace rvv::execution
