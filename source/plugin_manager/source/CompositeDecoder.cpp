#include "CompositeDecoder.hpp"

#include <algorithm>
#include <format>
#include <new>
#include <stdexcept>
#include <utility>

#include <common/ErrorHandling.hpp>
#include <isa/plugin/Encoding.hpp>

namespace {

[[nodiscard]] bool
Overlap(const rvv::isa::MaskMatch first, const rvv::isa::MaskMatch second)
{
    return ((first.match ^ second.match) & first.mask & second.mask) == 0;
}

[[nodiscard]] std::string
FormatEncoding(const rvv::isa::MaskMatch encoding)
{
    return std::format("mask={:#010x}, match={:#010x}", encoding.mask, encoding.match);
}

} // namespace

namespace rvv::plugins {

std::expected<void, error::Error>
CompositeDecoder::Add(DecoderPtr&& decoder) noexcept
{
    try
    {
        decoders_.push_back(std::move(decoder));
    }
    catch (const std::bad_alloc&)
    {
        return std::unexpected(error::Error::OutOfMemory);
    }
    catch (const std::length_error&)
    {
        return std::unexpected(error::Error::PluginLimitExceeded);
    }

    return {};
}

void
CompositeDecoder::RemoveLast() noexcept
{
    decoders_.pop_back();
}

std::expected<void, error::Error>
CompositeDecoder::ValidateEncodings() const try
{
    for (auto decoder_it = decoders_.cbegin(); decoder_it != decoders_.cend(); ++decoder_it)
    {
        const auto encodings = (*decoder_it)->Encodings();
        if (encodings.empty())
        {
            return std::unexpected(error::Error::PluginEncodingsMissing);
        }

        for (auto other_it = decoders_.cbegin(); other_it <= decoder_it; ++other_it)
        {
            const bool same_decoder = other_it == decoder_it;
            const auto other_encodings = same_decoder ? encodings : (*other_it)->Encodings();

            for (auto encoding_it = encodings.begin(); encoding_it != encodings.end(); ++encoding_it)
            {
                // Within one decoder, compare only with preceding encodings.
                const auto end_it = same_decoder ? encoding_it : other_encodings.end();
                const auto mask_match = encoding_it->mask_match;
                const auto conflict_it = std::find_if(
                    other_encodings.begin(), end_it, [mask_match](const isa::Encoding& encoding) {
                        return Overlap(mask_match, encoding.mask_match);
                    }
                );
                if (conflict_it != end_it)
                {
                    return error::ReportFailure(
                        "compare instruction encodings",
                        error::Error::PluginEncodingsOverlap,
                        std::format(
                            "{}: {} and {}",
                            same_decoder ? "within one decoder" : "between decoders",
                            FormatEncoding(conflict_it->mask_match), FormatEncoding(mask_match)
                        )
                    );
                }
            }
        }
    }

    return {};
}
catch (const std::bad_alloc&)
{
    return std::unexpected(error::Error::OutOfMemory);
}

std::optional<isa::GDecodedInstruction>
CompositeDecoder::Decode(const config::InstructionRaw raw) const noexcept
{
    for (const auto& decoder : decoders_)
    {
        if (const auto decoded = decoder->Decode(raw))
        {
            return decoded;
        }
    }
    return std::nullopt;
}

} // namespace rvv::plugins
