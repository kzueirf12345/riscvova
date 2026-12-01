from collections.abc import Sequence

from .instruction import Instruction


class ReferenceDecoder:
    @staticmethod
    def decode(raw: int, instructions: Sequence[Instruction]) -> Instruction | None:
        for instruction in instructions:
            if (raw & instruction.mask) == instruction.match:
                return instruction

        return None
