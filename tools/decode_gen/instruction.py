from dataclasses import dataclass


@dataclass(frozen=True)
class Instruction:
    name: str
    format: str
    mask: int
    match: int

    @classmethod
    def from_encoding(cls, name: str, encoding: str, instruction_format: str) -> "Instruction":
        bits = "".join(encoding.split())
        if len(bits) != 32 or set(bits) - {"0", "1", "?"}:
            raise ValueError(f"{name}: encoding must contain 32 bits using 0, 1 or ?")

        mask = int("".join("0" if bit == "?" else "1" for bit in bits), 2)
        match = int(bits.replace("?", "0"), 2)
        return cls(name=name, format=instruction_format, mask=mask, match=match)
