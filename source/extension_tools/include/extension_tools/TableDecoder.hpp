#pragma once

#include <span>

#include <isa/plugin/Encoding.hpp>
#include <isa/plugin/InstructionExecution.hpp>

namespace rvv::isa {
class IPluginDecoder;
}

namespace rvv::extension_tools {

[[nodiscard]] isa::IPluginDecoder*
CreateTableDecoder(
    std::span<const isa::Encoding> encodings, std::span<isa::InstructionExecutor* const> executors
) noexcept;

} // namespace rvv::extension_tools
