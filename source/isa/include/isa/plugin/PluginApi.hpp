#pragma once

#include <span>

#include <isa/plugin/Encoding.hpp>
#include <isa/plugin/IInstructionDecoder.hpp>

namespace rvv::isa {

class IPluginDecoder : public IInstructionDecoder {
public:
    // Exactly the encodings that Decode handles. The view stays valid for the decoder's lifetime.
    [[nodiscard]] virtual std::span<const Encoding>
    Encodings() const noexcept = 0;
};

} // namespace rvv::isa

extern "C" [[gnu::visibility("default")]] rvv::isa::IPluginDecoder*
rvv_create_decoder_v1() noexcept;

namespace rvv::isa {

using CreateDecoderV1 = decltype(&::rvv_create_decoder_v1);
inline constexpr char CREATE_DECODER_V1[] = "rvv_create_decoder_v1";

} // namespace rvv::isa
