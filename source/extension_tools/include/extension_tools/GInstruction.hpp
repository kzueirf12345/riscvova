#pragma once

#include <cstdint>

#include <common/Config.hpp>

namespace rvv::extension_tools {

class GInstruction {
public:
    explicit GInstruction(config::InstructionRaw raw) noexcept;

    [[nodiscard]] config::InstructionRaw
    Raw() const noexcept;

    [[nodiscard]] std::uint32_t Opcode() const noexcept;
    [[nodiscard]] std::uint32_t Rd()     const noexcept;
    [[nodiscard]] std::uint32_t Rs1()    const noexcept;
    [[nodiscard]] std::uint32_t Rs2()    const noexcept;
    [[nodiscard]] std::uint32_t Rs3()    const noexcept;
    [[nodiscard]] std::uint32_t Funct3() const noexcept;
    [[nodiscard]] std::uint32_t Funct7() const noexcept;

    [[nodiscard]] std::uint32_t Shamt()  const noexcept;
    [[nodiscard]] std::uint32_t Csr()    const noexcept;
    [[nodiscard]] std::uint32_t Zimm()   const noexcept;

    [[nodiscard]] std::uint32_t Rm()     const noexcept;
    [[nodiscard]] std::uint32_t Fmt()    const noexcept;
    [[nodiscard]] std::uint32_t Funct5() const noexcept;

    [[nodiscard]] std::uint32_t Fm()     const noexcept;
    [[nodiscard]] std::uint32_t Pred()   const noexcept;
    [[nodiscard]] std::uint32_t Succ()   const noexcept;

    [[nodiscard]] std::int32_t  ImmediateI() const noexcept;
    [[nodiscard]] std::int32_t  ImmediateS() const noexcept;
    [[nodiscard]] std::int32_t  ImmediateB() const noexcept;
    [[nodiscard]] std::uint32_t ImmediateU() const noexcept;
    [[nodiscard]] std::int32_t  ImmediateJ() const noexcept;

private:
    [[nodiscard]] std::uint32_t
    Bits(unsigned lsb, unsigned width) const noexcept;
    [[nodiscard]] static std::int32_t
    SignExtend(std::uint32_t value, unsigned width) noexcept;

    config::InstructionRaw raw_;
};

} // namespace rvv::extension_tools
