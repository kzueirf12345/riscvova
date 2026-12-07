#pragma once

#include <expected>
#include <memory>
#include <optional>
#include <vector>

#include <common/Error.hpp>
#include <isa/plugin/PluginApi.hpp>

namespace rvv::plugins {

class CompositeDecoder final : public isa::IInstructionDecoder {
    using DecoderPtr = std::unique_ptr<isa::IPluginDecoder>;

public:
    [[nodiscard]] std::expected<void, error::Error>
    Add(DecoderPtr&& decoder) noexcept;
    void
    RemoveLast() noexcept;
    [[nodiscard]] std::expected<void, error::Error>
    ValidateEncodings() const;

    [[nodiscard]] std::optional<isa::GDecodedInstruction>
    Decode(config::InstructionRaw raw) const noexcept override;

private:
    std::vector<DecoderPtr> decoders_;
};

} // namespace rvv::plugins
