#pragma once

#include <optional>

#include <common/Config.hpp>
#include <isa/plugin/GDecodedInstruction.hpp>

namespace rvv::isa {

class IInstructionDecoder {
public:
    virtual ~IInstructionDecoder() = default;

    [[nodiscard]] virtual std::optional<GDecodedInstruction>
    Decode(config::InstructionRaw raw) const noexcept = 0;
};

} // namespace rvv::isa
