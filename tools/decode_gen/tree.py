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
