from collections.abc import Sequence
from dataclasses import dataclass

from .instruction import Instruction


@dataclass(frozen=True)
class Branch:
    """Choose a child by raw & mask; a missing key rejects the word"""

    mask: int
    children: dict[int, "Node"]


@dataclass(frozen=True)
class Leaf:
    """A single candidate that still needs a full mask check"""

    instruction: Instruction


@dataclass(frozen=True)
class Linear:
    """Candidates to check in sequence when no branch can split them"""

    instructions: tuple[Instruction, ...]


@dataclass(frozen=True)
class Reject:
    """No instruction matches"""


Node = Branch | Leaf | Linear | Reject


class DecisionTree:
    def __init__(self, instructions: Sequence[Instruction]) -> None:
        self._root = self._build_node(instructions)

    @classmethod
    def _build_node(cls, instructions: Sequence[Instruction]) -> Node:
        if not instructions:
            return Reject()
        if len(instructions) == 1:
            return Leaf(instructions[0])

        common_mask = instructions[0].mask
        for instruction in instructions:
            common_mask &= instruction.mask

        groups: dict[int, list[Instruction]] = {}
        for instruction in instructions:
            key = instruction.match & common_mask
            groups.setdefault(key, []).append(instruction)

        if len(groups) == 1:
            return Linear(tuple(instructions))

        children = {
            key: cls._build_node(group)
            for key, group in groups.items()
        }
        return Branch(mask=common_mask, children=children)
