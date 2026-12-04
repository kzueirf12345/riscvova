import argparse
import sys
from pathlib import Path

from .cpp_codegen import CppCodeGenerator
from .instruction import Instruction
from .parser import InstructionParser
from .tree import DecisionTree
from .validator import InstructionValidator


def __generate_decoder__(input_path: Path, common_header: str) -> str:
    definitions = InstructionParser.parse(input_path)
    instructions = [
        Instruction.from_encoding(name, definition["encoding"], definition["format"])
        for name, definition in definitions.items()
    ]
    InstructionValidator.validate(instructions)
    tree = DecisionTree(instructions)
    extension = input_path.stem.removesuffix(".cfg")
    return CppCodeGenerator.emit(extension, instructions, tree, common_header=common_header)


def main() -> None:
    cli = argparse.ArgumentParser(description="Generate a C++ decoder from an ISA YAML file")
    cli.add_argument("input", type=Path, help="path to an ISA YAML file")
    cli.add_argument(
        "--common-header",
        default=CppCodeGenerator.COMMON_HEADER,
        metavar="PATH",
        help="path to use in the common header include (default: %(default)s)",
    )
    cli.add_argument("-o", "--output", type=Path, help="output header path (default: stdout)")
    args = cli.parse_args()

    try:
        header = __generate_decoder__(args.input, args.common_header)
        if args.output is None:
            sys.stdout.write(header)
        else:
            args.output.write_text(header, encoding="utf-8")
    except (OSError, ValueError) as error:
        cli.error(f"{args.input}: {error}")


if __name__ == "__main__":
    main()
