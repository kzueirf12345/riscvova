#include <extension_tools/GInstruction.hpp>

namespace rvv::extension_tools {

GInstruction::GInstruction(const config::InstructionRaw raw) noexcept
    : raw_(raw)
{}

config::InstructionRaw
GInstruction::Raw() const noexcept
{
    return raw_;
}

std::uint32_t GInstruction::Opcode() const noexcept { return Bits( 0,  7); }
std::uint32_t GInstruction::Rd()     const noexcept { return Bits( 7,  5); }
std::uint32_t GInstruction::Rs1()    const noexcept { return Bits(15,  5); }
std::uint32_t GInstruction::Rs2()    const noexcept { return Bits(20,  5); }
std::uint32_t GInstruction::Rs3()    const noexcept { return Bits(27,  5); }
std::uint32_t GInstruction::Funct3() const noexcept { return Bits(12,  3); }
std::uint32_t GInstruction::Funct7() const noexcept { return Bits(25,  7); }

std::uint32_t GInstruction::Shamt()  const noexcept { return Rs2();        }
std::uint32_t GInstruction::Csr()    const noexcept { return Bits(20, 12); }
std::uint32_t GInstruction::Zimm()   const noexcept { return Rs1();        }

std::uint32_t GInstruction::Rm()     const noexcept { return Funct3();     }
std::uint32_t GInstruction::Fmt()    const noexcept { return Bits(25,  2); }
std::uint32_t GInstruction::Funct5() const noexcept { return Rs3();        }

std::uint32_t GInstruction::Fm()     const noexcept { return Bits(28,  4); }
std::uint32_t GInstruction::Pred()   const noexcept { return Bits(24,  4); }
std::uint32_t GInstruction::Succ()   const noexcept { return Bits(20,  4); }

std::int32_t
GInstruction::ImmediateI() const noexcept
{
    return SignExtend(Bits(20, 12), 12);
}

std::int32_t
GInstruction::ImmediateS() const noexcept
{
    const auto immediate =
        (Bits(25,  7) <<  5) |
         Bits( 7,  5);
    return SignExtend(immediate, 12);
}

std::int32_t
GInstruction::ImmediateB() const noexcept
{
    const auto immediate =
        (Bits(31,  1) << 12) |
        (Bits( 7,  1) << 11) |
        (Bits(25,  6) <<  5) |
        (Bits( 8,  4) <<  1);
    return SignExtend(immediate, 13);
}

std::uint32_t
GInstruction::ImmediateU() const noexcept
{
    return raw_ & 0xFFFFF000u;
}

std::int32_t
GInstruction::ImmediateJ() const noexcept
{
    const auto immediate =
        (Bits(31,  1) << 20) |
        (Bits(12,  8) << 12) |
        (Bits(20,  1) << 11) |
        (Bits(21, 10) <<  1);
    return SignExtend(immediate, 21);
}

std::uint32_t
GInstruction::Bits(const unsigned lsb, const unsigned width) const noexcept
{
    return (raw_ >> lsb) & ((std::uint32_t{1} << width) - 1);
}

std::int32_t
GInstruction::SignExtend(
    const std::uint32_t value, const unsigned width
) noexcept
{
    const auto sign_bit = std::uint32_t{1} << (width - 1);
    return static_cast<std::int32_t>(value ^ sign_bit) - static_cast<std::int32_t>(sign_bit);
}

} // namespace rvv::extension_tools
