from collections.abc import Iterable

from ..instruction import Instruction


INSTRUCTION_FORMATS = frozenset(("R", "R4", "I", "S", "B", "U", "J"))


class CppEncodingWriter:
    @staticmethod
    def write(instructions: Iterable[Instruction]) -> str:
        entries = []
        for instruction in instructions:
            if instruction.format not in INSTRUCTION_FORMATS:
                raise ValueError(
                    f"{instruction.name}: unknown instruction format {instruction.format!r}"
                )
            entries.append(
                f"    isa::Encoding{{{{{instruction.mask:#010x}u, {instruction.match:#010x}u}}, "
                f"isa::InstructionFormat::{instruction.format}}},"
            )

        array_type = "std::array" if entries else "std::array<isa::Encoding, 0>"
        return "\n".join((
            f"constexpr {array_type} ENCODINGS{{",
            *entries,
            "};",
        ))
