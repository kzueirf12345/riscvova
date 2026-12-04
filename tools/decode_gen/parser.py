from pathlib import Path
from typing import TypedDict

import yaml


class InstructionDefinition(TypedDict):
    encoding: str
    format: str


def __validate_definition__(name: str, definition: object) -> None:
    if not isinstance(definition, dict):
        raise ValueError(f"{name}: expected an instruction definition")

    instruction_format = definition.get("format")
    if not isinstance(instruction_format, str) or not instruction_format.strip():
        raise ValueError(f"{name}: expected a non-empty format string")

    if not isinstance(definition.get("encoding"), str):
        raise ValueError(f"{name}: expected an encoding string")


class InstructionParser:
    @staticmethod
    def parse(path: Path) -> dict[str, InstructionDefinition]:
        try:
            with path.open(encoding="utf-8") as source_file:
                definitions = yaml.safe_load(source_file)
        except yaml.YAMLError as error:
            raise ValueError(f"invalid YAML: {error}") from error

        if not isinstance(definitions, dict):
            raise ValueError("yaml generated definitions is not a dict")

        for name, definition in definitions.items():
            if not isinstance(name, str) or not name.strip():
                raise ValueError(f"{name!r}: expected a non-empty instruction name")
            __validate_definition__(name, definition)

        return definitions
