import argparse
import sys
from pathlib import Path

from .cpp_codegen import CppCodeGenerator
from .instruction import Instruction
from .parser import InstructionParser
from .tree import DecisionTree
from .validator import InstructionValidator


def main() -> None:
    cli = argparse.ArgumentParser(description="Generate a C++ decoder from an ISA YAML file")
    cli.add_argument("input", type=Path, help="path to an ISA YAML file")
    cli.add_argument("-o", "--output", type=Path, help="output header path (default: stdout)")
    args = cli.parse_args()

    try:
        definitions = InstructionParser.parse(args.input)
        instructions = [
            Instruction.from_encoding(name, definition["encoding"], definition["format"])
            for name, definition in definitions.items()
        ]
        InstructionValidator.validate(instructions)
        tree = DecisionTree(instructions)

        extension = args.input.stem.removesuffix(".cfg")
        header = CppCodeGenerator.emit(extension, instructions, tree)
        if args.output is None:
            sys.stdout.write(header)
        else:
            args.output.write_text(header, encoding="utf-8")
    except (OSError, ValueError) as error:
        cli.error(f"{args.input}: {error}")


if __name__ == "__main__":
    main()
