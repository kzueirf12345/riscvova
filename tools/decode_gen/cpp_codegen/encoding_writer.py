from ..instruction import Instruction


class CppEncodingWriter:
    @staticmethod
    def write(instruction_ids: dict[Instruction, str]) -> str:
        entries = [
            f"    Encoding{{InstructionId::{name}, "
            f"{instruction.mask:#010x}u, {instruction.match:#010x}u}},"
            for instruction, name in instruction_ids.items()
        ]
        return "\n".join((
            "using Encoding = rvv::isa::Encoding<InstructionId>;",
            "",
            f"inline constexpr std::array<Encoding, {len(instruction_ids)}> ENCODINGS{{",
            *entries,
            "};",
        ))
