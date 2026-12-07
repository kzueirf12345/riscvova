from collections.abc import Sequence


class CppIncludeWriter:
    def __init__(self, headers: Sequence[str]) -> None:
        self.__headers__ = tuple(headers)

    def write(self) -> str:
        return "\n".join(f"#include <{header}>" for header in self.__headers__)
