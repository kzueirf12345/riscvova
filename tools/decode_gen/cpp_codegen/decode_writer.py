from collections.abc import Mapping, Sequence

from ..instruction import Instruction
from ..tree import Branch, DecisionTree, Leaf, Linear, Reject, WalkEvent, WalkEventKind


class CppDecodeWriter:
    def __init__(self, executor_names: Mapping[Instruction, str]) -> None:
        self.__executor_names__ = executor_names

    def write(self, tree: DecisionTree) -> str:
        return "\n".join((
            "    [[nodiscard]] std::optional<isa::GDecodedInstruction>",
            "    Decode([[maybe_unused]] const config::InstructionRaw raw) const noexcept override",
            "    {",
            *self.__emit_body__(tree),
            "    }",
        ))

    def __emit_body__(self, tree: DecisionTree) -> list[str]:
        self.__lines__: list[str] = []
        self.__indentation__ = "        "
        self.__checked_masks__ = [0]

        for event in tree.walk():
            if event.kind is WalkEventKind.ENTER:
                self.__enter_node__(event)
            else:
                self.__leave_node__(event)

        return self.__lines__

    def __enter_node__(self, event: WalkEvent) -> None:
        if event.key is not None:
            # The parent switch already excludes bits checked before it.
            case_key = event.key & ~self.__checked_masks__[-2]
            self.__lines__.append(f"{self.__indentation__}case {case_key:#010x}u:")
            self.__indentation__ += "    "

        match event.node:
            case Branch() as branch:
                self.__open_branch__(branch)
            case Leaf() as leaf:
                self.__emit_leaf__(leaf)
            case Linear() as linear:
                self.__emit_linear__(linear)
            case Reject():
                self.__emit_reject__()

    def __leave_node__(self, event: WalkEvent) -> None:
        if isinstance(event.node, Branch):
            self.__close_branch__()

        if event.key is not None:
            self.__indentation__ = self.__indentation__[:-4]

    def __open_branch__(self, branch: Branch) -> None:
        checked_mask = self.__checked_masks__[-1]
        remaining_mask = branch.mask & ~checked_mask

        self.__lines__.append(f"{self.__indentation__}switch (raw & {remaining_mask:#010x}u) {{")
        self.__checked_masks__.append(checked_mask | branch.mask)
        self.__indentation__ += "    "

    def __close_branch__(self) -> None:
        self.__checked_masks__.pop()

        case_indentation = self.__indentation__
        self.__lines__.append(f"{case_indentation}default:")
        self.__indentation__ += "    "
        self.__emit_reject__()

        self.__indentation__ = case_indentation[:-4]
        self.__lines__.append(f"{self.__indentation__}}}")

    def __emit_leaf__(self, leaf: Leaf) -> None:
        self.__emit_checks__((leaf.instruction,))

    def __emit_linear__(self, linear: Linear) -> None:
        self.__emit_checks__(linear.instructions)

    def __emit_reject__(self) -> None:
        self.__lines__.append(f"{self.__indentation__}return std::nullopt;")

    def __emit_checks__(self, candidates: Sequence[Instruction]) -> None:
        checked_mask = self.__checked_masks__[-1]
        indentation = self.__indentation__

        for instruction in candidates:
            name = self.__executor_names__[instruction]
            decoded = f"isa::GDecodedInstruction{{raw, isa::InstructionFormat::{instruction.format}, Execute_{name}}}"
            remaining_mask = instruction.mask & ~checked_mask

            if remaining_mask == 0:
                self.__lines__.append(f"{indentation}return {decoded};")
                return

            remaining_match = instruction.match & remaining_mask
            self.__lines__.extend((
                f"{indentation}if ((raw & {remaining_mask:#010x}u) "
                f"== {remaining_match:#010x}u) {{",
                f"{indentation}    return {decoded};",
                f"{indentation}}}",
            ))

        self.__emit_reject__()
