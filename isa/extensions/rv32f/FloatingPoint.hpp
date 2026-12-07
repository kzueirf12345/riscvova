#pragma once

#include <cfenv>
#include <cstdint>

#include <common/ErrorHandling.hpp>
#include <extension_tools/GInstruction.hpp>
#include <gpu/GuestContext.hpp>
#include <isa/plugin/InstructionExecution.hpp>

namespace rvv::extensions::rv32f {

using config::GRegisterValue;
using extension_tools::GInstruction;

constexpr GRegisterValue SIGN_MASK = 0x80000000u;
constexpr GRegisterValue EXPONENT_MASK = 0x7f800000u;
constexpr GRegisterValue QUIET_NAN_BIT = 0x00400000u;
constexpr GRegisterValue CANONICAL_NAN = EXPONENT_MASK | QUIET_NAN_BIT;

constexpr GRegisterValue FLAG_INEXACT = 1u << 0;
constexpr GRegisterValue FLAG_UNDERFLOW = 1u << 1;
constexpr GRegisterValue FLAG_OVERFLOW = 1u << 2;
constexpr GRegisterValue FLAG_DIVIDE_BY_ZERO = 1u << 3;
constexpr GRegisterValue FLAG_INVALID = 1u << 4;

enum class RoundingMode : GRegisterValue {
    NearestEven,
    TowardZero,
    Down,
    Up,
    NearestMaxMagnitude,
    Dynamic = 7,
};

[[nodiscard]] bool
IsNaN(GRegisterValue bits) noexcept;

[[nodiscard]] bool
IsSignalingNaN(GRegisterValue bits) noexcept;

[[nodiscard]] std::expected<RoundingMode, error::Error>
ResolveRoundingMode(const GInstruction& g_instruction, const execution::GuestContext& guest);

[[nodiscard]] std::expected<void, error::Error>
AccrueFlags(execution::GuestContext& guest, GRegisterValue flags);

class HostFloatEnvironment {
public:
    explicit HostFloatEnvironment(RoundingMode mode) noexcept;
    ~HostFloatEnvironment();

    HostFloatEnvironment(const HostFloatEnvironment&) = delete;
    HostFloatEnvironment&
    operator=(const HostFloatEnvironment&) = delete;

    [[nodiscard]] bool
    IsReady() const noexcept;

    [[nodiscard]] GRegisterValue
    Flags() const noexcept;

private:
    std::fenv_t saved_{};
    bool saved_valid_;
    bool ready_;
};

} // namespace rvv::extensions::rv32f
