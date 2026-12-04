from textwrap import dedent

from ..instruction import Instruction


class CppEncodingWriter:
    @staticmethod
    def write(instruction_ids: dict[Instruction, str]) -> str:
        encoding_type = dedent("""\
            struct Encoding {
                InstructionId id;
                std::uint32_t mask;
                std::uint32_t match;
            };"""
        )
        entries = [
            f"    Encoding{{InstructionId::{name}, "
            f"{instruction.mask:#010x}u, {instruction.match:#010x}u}},"
            for instruction, name in instruction_ids.items()
        ]
        return "\n".join((
            encoding_type,
            "",
            f"inline constexpr std::array<Encoding, {len(instruction_ids)}> ENCODINGS{{",
            *entries,
            "};",
        ))
