from ..instruction import Instruction


INSTRUCTION_FORMATS = frozenset(("R", "R4", "I", "S", "B", "U", "J"))


class CppEncodingWriter:
    @staticmethod
    def write(instruction_ids: dict[Instruction, str]) -> str:
        entries = []
        for instruction, name in instruction_ids.items():
            if instruction.format not in INSTRUCTION_FORMATS:
                raise ValueError(
                    f"{instruction.name}: unknown instruction format {instruction.format!r}"
                )
            entries.append(
                f"    Encoding{{InstructionId::{name}, "
                f"{instruction.mask:#010x}u, {instruction.match:#010x}u, "
                f"InstructionFormat::{instruction.format}}},"
            )

        return "\n".join((
            "using Encoding = rvv::isa::Encoding<InstructionId>;",
            "",
            f"inline constexpr std::array<Encoding, {len(instruction_ids)}> ENCODINGS{{",
            *entries,
            "};",
        ))
