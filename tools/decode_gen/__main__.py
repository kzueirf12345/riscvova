import argparse
from pathlib import Path

from .instruction import Instruction
from .parser import InstructionParser
from .tree import DecisionTree
from .validator import InstructionValidator


def main() -> None:
    cli = argparse.ArgumentParser(description="Load instruction definitions from a YAML file")
    cli.add_argument("input", type=Path, help="path to an ISA YAML file")
    args = cli.parse_args()

    try:
        definitions = InstructionParser.parse(args.input)
        instructions = [
            Instruction.from_encoding(name, definition["encoding"], definition["format"])
            for name, definition in definitions.items()
        ]
        InstructionValidator.validate(instructions)
        tree = DecisionTree(instructions)
    except (OSError, ValueError) as error:
        cli.error(f"{args.input}: {error}")

    print(f"Loaded {len(instructions)} instructions from {args.input}")


if __name__ == "__main__":
    main()
