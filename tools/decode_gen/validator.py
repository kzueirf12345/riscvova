from collections.abc import Sequence
from itertools import combinations

from .instruction import Instruction


class InstructionValidator:
    @staticmethod
    def validate(instructions: Sequence[Instruction]) -> None:
        for first, second in combinations(instructions, 2):
            common_mask = first.mask & second.mask
            different_bits = first.match ^ second.match
            if (different_bits & common_mask) == 0:
                raise ValueError(f"{first.name} and {second.name}: overlapping encodings")
