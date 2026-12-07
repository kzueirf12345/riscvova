#pragma once

#include <expected>

#include <common/Config.hpp>
#include <common/Error.hpp>

namespace rvv::gmemory {
class GMemory;
class GRegisters;
}

namespace rvv::execution {

class GPU {
public:
    GPU(gmemory::GMemory& g_memory, gmemory::GRegisters& g_registers) noexcept;

    [[nodiscard]] std::expected<void, error::Error> Run();

private:
    [[nodiscard]] std::expected<config::InstructionRaw, error::Error>
    FetchInstruction(config::GAddress g_pc) const;

    gmemory::GMemory& g_memory_;
    gmemory::GRegisters& g_registers_;
};

} // namespace rvv::execution
