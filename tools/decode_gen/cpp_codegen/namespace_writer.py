class CppNamespaceWriter:
    def __init__(self, name: str = "") -> None:
        self.__name_suffix__ = f" {name}" if name else ""

    def start(self) -> str:
        return f"namespace{self.__name_suffix__} {{"

    def end(self) -> str:
        return f"}} // namespace{self.__name_suffix__}"
