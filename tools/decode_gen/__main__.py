import argparse
import sys
from pathlib import Path

from .cpp_codegen import CppCodeGenerator
from .instruction import Instruction
from .parser import InstructionParser
from .validator import InstructionValidator


def __generate_decoder__(input_path: Path) -> str:
    definitions = InstructionParser.parse(input_path)
    instructions = [
        Instruction.from_encoding(name, definition["encoding"], definition["format"])
        for name, definition in definitions.items()
    ]
    InstructionValidator.validate(instructions)
    extension = input_path.stem.removesuffix(".cfg")
    return CppCodeGenerator.emit(extension, instructions)


def main() -> None:
    cli = argparse.ArgumentParser(description="Generate a C++ decoder plugin from an ISA YAML file")
    cli.add_argument("input", type=Path, help="path to the plugin's ISA YAML file")
    cli.add_argument("-o", "--output", type=Path, help="output C++ source path (default: stdout)")
    args = cli.parse_args()

    try:
        source = __generate_decoder__(args.input)
        if args.output is None:
            sys.stdout.write(source)
        else:
            args.output.write_text(source, encoding="utf-8")
    except (OSError, ValueError) as error:
        cli.error(f"{args.input}: {error}")


if __name__ == "__main__":
    main()
