#include <extension_tools/TableDecoder.hpp>

#include <algorithm>
#include <cstddef>
#include <new>
#include <optional>

#include <isa/plugin/PluginApi.hpp>

namespace rvv::extension_tools {

namespace {

class TableDecoder final : public isa::IPluginDecoder {
public:
    TableDecoder(
        const std::span<const isa::Encoding> encodings,
        const std::span<isa::InstructionExecutor* const> executors
    ) noexcept
        : encodings_(encodings), executors_(executors)
    {}

    [[nodiscard]] std::span<const isa::Encoding>
    Encodings() const noexcept override
    {
        return encodings_;
    }

    [[nodiscard]] std::optional<isa::GDecodedInstruction>
    Decode(const config::InstructionRaw raw) const noexcept override
    {
        for (std::size_t index = 0; index < encodings_.size(); ++index)
        {
            const auto& encoding = encodings_[index];
            const auto [mask, match] = encoding.mask_match;
            if ((raw & mask) == match)
            {
                return isa::GDecodedInstruction{raw, encoding.format, *executors_[index]};
            }
        }

        return std::nullopt;
    }

private:
    const std::span<const isa::Encoding> encodings_;
    const std::span<isa::InstructionExecutor* const> executors_;
};

} // namespace

isa::IPluginDecoder*
CreateTableDecoder(
    const std::span<const isa::Encoding> encodings,
    const std::span<isa::InstructionExecutor* const> executors
) noexcept
{
    if (encodings.size() != executors.size() || std::ranges::find(executors, nullptr) != executors.end())
    {
        return nullptr;
    }

    return new (std::nothrow) TableDecoder(encodings, executors);
}

} // namespace rvv::extension_tools
