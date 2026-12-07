import re
from collections.abc import Sequence

from ..instruction import Instruction
from ..tree import DecisionTree
from .plugin_writer import CppPluginWriter


def __identifier__(value: str) -> str:
    identifier = re.sub(r"[^a-zA-Z0-9]+", "_", value).strip("_")
    if not identifier:
        raise ValueError(f"{value!r}: cannot form a C++ identifier")
    if identifier[0].isdigit():
        return f"ID_{identifier}"
    return identifier


class CppCodeGenerator:
    @classmethod
    def emit(
        cls,
        extension: str,
        instructions: Sequence[Instruction],
    ) -> str:
        namespace = f"rvv::extensions::{__identifier__(extension.lower())}"
        executor_names = cls.__make_executor_names__(instructions)

        return CppPluginWriter(namespace, executor_names).write(DecisionTree(instructions))

    @staticmethod
    def __make_executor_names__(
        instructions: Sequence[Instruction],
    ) -> dict[Instruction, str]:
        executor_names: dict[Instruction, str] = {}
        names: set[str] = set()
        for instruction in instructions:
            name = __identifier__(instruction.name.upper())
            if name in names:
                raise ValueError(f"{instruction.name}: duplicate C++ executor name Execute_{name}")
            names.add(name)
            executor_names[instruction] = name
        return executor_names
