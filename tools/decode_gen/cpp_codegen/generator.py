import re
from collections.abc import Sequence

from ..instruction import Instruction
from ..tree import DecisionTree
from .decode_writer import CppDecodeWriter
from .encoding_writer import CppEncodingWriter
from .header_writer import CppHeaderWriter
from .instruction_id_writer import CppInstructionIdWriter


def __identifier__(value: str) -> str:
    identifier = re.sub(r"[^a-zA-Z0-9]+", "_", value).strip("_")
    if not identifier:
        raise ValueError(f"{value!r}: cannot form a C++ identifier")
    if identifier[0].isdigit():
        return f"ID_{identifier}"
    return identifier


class CppCodeGenerator:
    STANDARD_HEADERS = ("<array>", "<cstdint>", "<optional>")
    COMMON_HEADER = "decoder_common.hpp"

    @classmethod
    def emit(
        cls,
        extension: str,
        instructions: Sequence[Instruction],
        tree: DecisionTree,
        *,
        common_header: str = COMMON_HEADER,
    ) -> str:
        namespace = f"rvv::isa::decoder_{__identifier__(extension.lower())}"
        instruction_ids = cls.__make_instruction_ids__(instructions)

        header_writer = CppHeaderWriter(namespace)
        sections = (
            header_writer.start(*cls.STANDARD_HEADERS, f'"{common_header}"'),
            CppInstructionIdWriter.write(instruction_ids.values()),
            CppEncodingWriter.write(instruction_ids),
            CppDecodeWriter(instruction_ids).write(tree),
            header_writer.end(),
        )
        return "\n\n".join(sections) + "\n"

    @staticmethod
    def __make_instruction_ids__(
        instructions: Sequence[Instruction],
    ) -> dict[Instruction, str]:
        instruction_ids: dict[Instruction, str] = {}
        names: set[str] = set()
        for instruction in instructions:
            name = __identifier__(instruction.name.upper())
            if name in names:
                raise ValueError(f"{instruction.name}: duplicate C++ instruction ID {name}")
            names.add(name)
            instruction_ids[instruction] = name
        return instruction_ids
