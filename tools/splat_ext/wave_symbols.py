"""Symbol files and assembly output shared by the wave segment types.

Symbols live in config/<version>/wave/<wave>.txt instead of symbol_addrs because
waves overlap in memory, and splat only matches the first overlay at an address.
"""

import re
from collections.abc import Iterable, Iterator
from itertools import pairwise
from typing import NamedTuple

from splat.segtypes.segment import Segment
from splat.util import log, options

SYMBOL_RE = re.compile(r"(\w+) = (0x[0-9A-Fa-f]+);(?: // type:(\w+))?")


class Symbol(NamedTuple):
    name: str
    kind: str | None


def load(wave: str) -> dict[int, Symbol]:
    """Return the symbols of a wave by address."""
    path = options.opts.symbol_addrs_paths[0].parents[1] / "wave" / f"{wave}.txt"
    symbols = {}
    for number, line in enumerate(path.read_text().splitlines(), start=1):
        if not line or line.startswith("//"):
            continue
        match = SYMBOL_RE.fullmatch(line)
        if match is None:
            log.error(f"{path}:{number}: cannot parse {line!r}")
        name, addr, kind = match.groups()
        symbols[int(addr, 16)] = Symbol(name, kind)
    return symbols


def load_for(segment: Segment) -> dict[int, Symbol]:
    """Return the symbols of the wave a segment is named after."""
    return load(segment.name.rpartition("/")[2])


def spans(starts: Iterable[int], end: int) -> Iterator[tuple[int, int]]:
    """Split the range up to `end` at each of `starts`."""
    return pairwise([*sorted(starts), end])


def label(name: str | None, lines: list[str]) -> list[str]:
    """Wrap `lines` in a data label, if there is a name for it."""
    if name:
        lines = [f"dlabel {name}", *lines, f"enddlabel {name}"]
    return [*lines, ""]


def write_asm(segment: Segment, lines: list[str]) -> None:
    path = segment.out_path()
    path.parent.mkdir(parents=True, exist_ok=True)
    header = ['.include "macro.inc"', "", segment.get_section_asm_line(), ""]
    path.write_text("\n".join(header + lines))
