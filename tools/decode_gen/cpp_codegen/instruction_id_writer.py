from collections.abc import Iterable


class CppInstructionIdWriter:
    @staticmethod
    def write(names: Iterable[str]) -> str:
        entries = [
            f"    {name} = {index},"
            for index, name in enumerate(names)
        ]
        return "\n".join((
            "enum class InstructionId : std::uint32_t {",
            *entries,
            "};",
        ))
