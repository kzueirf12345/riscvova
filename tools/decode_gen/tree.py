from collections.abc import Iterator, Sequence
from dataclasses import dataclass
from enum import Enum, auto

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


class WalkEventKind(Enum):
    ENTER = auto()
    LEAVE = auto()


@dataclass(frozen=True)
class WalkEvent:
    kind: WalkEventKind
    node: Node
    key: int | None  # The parent's case value. None for the root.


class DecisionTree:
    def __init__(self, instructions: Sequence[Instruction]) -> None:
        self.__root__ = self.__build_node__(instructions)

    def __iter__(self) -> Iterator[WalkEvent]:
        return self.walk()

    def walk(self) -> Iterator[WalkEvent]:
        yield from self.__walk_node__(self.__root__, None)

    @classmethod
    def __walk_node__(cls, node: Node, key: int | None) -> Iterator[WalkEvent]:
        yield WalkEvent(WalkEventKind.ENTER, node, key)
        if isinstance(node, Branch):
            for child_key, child in node.children.items():
                yield from cls.__walk_node__(child, child_key)
        yield WalkEvent(WalkEventKind.LEAVE, node, key)

    @classmethod
    def __build_node__(cls, instructions: Sequence[Instruction]) -> Node:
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
            key: cls.__build_node__(group)
            for key, group in groups.items()
        }
        return Branch(mask=common_mask, children=children)
