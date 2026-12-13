"""Segment type for the models, animations and display lists of a wave.

- { start: 0xE3C1C0, type: wave, name: wave/goemon_anim, refs: [goemon_model] }

`refs` names the other waves this one points into. Display lists and animation
headers are found by scanning, and the rest by following their pointers.
"""

import struct
import sys
from pathlib import Path
from typing import NamedTuple

from splat.segtypes.common.segment import CommonSegment
from splat.util import log, options

sys.path.append(str(Path(__file__).parent))
import wave_gfx
import wave_symbols
from wave_gfx import COMMAND_SIZE

G_MOVEMEM = 0x03
G_VTX = 0x04
G_DL = 0x06
G_SETTIMG = 0xFD
POINTER_OPS = {G_MOVEMEM, G_VTX, G_DL, G_SETTIMG}

PIPE_SYNC = bytes.fromhex("E7000000 00000000")
END_DL = bytes.fromhex("B8000000 00000000")

VTX_SIZE = 16
JOINT_SIZE = 24
TEXTURE_SIZE = 0x1000

HEADER_KINDS = {"anim", "hit", "events"}
LINE_SIZES = {
    "dl": COMMAND_SIZE,
    "header": 4,
    "joint": JOINT_SIZE,
    "raw": 4,
    "vtx": VTX_SIZE,
}
DEFAULT_LINE_SIZE = 16


class Region(NamedTuple):
    end: int
    kind: str


class Header(NamedTuple):
    is_anim: bool
    count: int
    keys: int
    items: int


def join_hex(values, digits: int) -> str:
    return ", ".join(f"0x{value:0{digits}X}" for value in values)


def offset_suffix(offset: int) -> str:
    return f" + 0x{offset:X}" if offset else ""


class N64SegWave(CommonSegment):
    @staticmethod
    def is_data() -> bool:
        return True

    def get_linker_section(self) -> str:
        return ".data"

    def get_section_flags(self) -> str:
        return "wa"

    def out_path(self) -> Path:
        return options.opts.data_path / self.dir / f"{self.name}.data.s"

    def should_scan(self) -> bool:
        return False

    def should_split(self) -> bool:
        return self.extract

    def split(self, rom_bytes: bytes) -> None:
        self.data = rom_bytes[self.rom_start : self.rom_end]
        self.start = self.vram_start
        self.end = self.start + len(self.data)

        refs = self.yaml.get("refs", []) if isinstance(self.yaml, dict) else []
        self.symbols = wave_symbols.load_for(self)
        self.ref_symbols = [wave_symbols.load(ref) for ref in refs]

        self.regions: dict[int, Region] = {}
        self.find_regions()

        self.labels = {
            addr: f"D_{addr:08X}_{self.rom(addr):X}" for addr in self.regions
        }
        self.labels |= {a: sym.name for a, sym in self.symbols.items() if a in self}
        wave_symbols.write_asm(self, self.disassemble())

    def __contains__(self, addr: int) -> bool:
        return self.start <= addr < self.end

    def rom(self, addr: int) -> int:
        return self.rom_start + addr - self.start

    def read(self, addr: int, size: int) -> bytes:
        offset = addr - self.start
        return self.data[offset : offset + size]

    def read_words(self, addr: int, count: int) -> tuple[int, ...]:
        return struct.unpack_from(f">{count}I", self.data, addr - self.start)

    def add_region(self, start: int, end: int, kind: str) -> None:
        if start in self.regions:
            end = max(end, self.regions[start].end)
        self.regions[start] = Region(end, kind)

    def find_regions(self) -> None:
        if any(symbol.kind == "dl" for symbol in self.symbols.values()):
            self.find_display_lists()
            self.find_display_list_data()
        self.find_headers()

        for addr, (name, kind) in self.symbols.items():
            if kind in HEADER_KINDS and addr in self and not self.read_header(addr):
                log.error(f"{name}: no header at 0x{addr:08X}")

    def find_display_lists(self) -> None:
        valid = wave_gfx.valid_commands(self.data)
        start = self.start
        for addr in range(self.start, self.end - COMMAND_SIZE + 1, COMMAND_SIZE):
            next_addr = addr + COMMAND_SIZE
            if addr - self.start not in valid:
                start = next_addr
            elif self.read(addr, COMMAND_SIZE) == END_DL:
                # Vertices and lights can pass for commands. Every list starts with a
                # pipe sync, so skip to the first one.
                while start < addr and self.read(start, COMMAND_SIZE) != PIPE_SYNC:
                    start += COMMAND_SIZE
                if start < addr:
                    self.add_region(start, next_addr, "dl")
                start = next_addr

        for addr, (name, kind) in self.symbols.items():
            if kind == "dl" and addr not in self.regions:
                log.error(f"{name}: no display list at 0x{addr:08X}")

    def find_display_list_data(self) -> None:
        for start, region in list(self.regions.items()):
            for addr in range(start, region.end, COMMAND_SIZE):
                w0, w1 = self.read_words(addr, 2)
                if w1 not in self:
                    continue
                op = w0 >> 24
                if op == G_VTX:
                    count = w0 >> 10 & 0x3F
                    self.add_region(w1, w1 + count * VTX_SIZE, "vtx")
                elif op == G_MOVEMEM:
                    self.add_region(w1, w1 + (w0 & 0xFFFF), "light")

    def read_header(self, addr: int) -> Header | None:
        if addr + 12 > self.end:
            return None
        word, keys, items = self.read_words(addr, 3)
        count = word >> 8 & 0x7FFF
        frames = word & 0xFF
        if word & 0x7F000000 or not count or not frames:
            return None
        if not self.start <= keys < items < addr or items % 2:
            return None
        return Header(bool(word >> 31), count, keys, items)

    def find_headers(self) -> None:
        known = [(start, region.end) for start, region in self.regions.items()]
        for addr in range(self.start, self.end, 4):
            header = self.read_header(addr)
            if not header or any(start <= addr < end for start, end in known):
                continue
            self.add_region(header.keys, header.items, "keys")
            if header.is_anim:
                self.add_region(addr, addr + 8 + 4 * header.count, "header")
                for root in self.read_words(addr + 8, header.count):
                    self.add_joints(root)
            else:
                self.add_region(addr, addr + 12, "header")
                self.add_region(header.items, addr, "halves")

    def add_joints(self, root: int) -> None:
        pending = [root]
        seen = set()
        while pending:
            addr = pending.pop()
            if addr in seen:
                continue
            seen.add(addr)
            # Child and sibling, as distances in joints.
            links = struct.unpack(">2b", self.read(addr + 4, 2))
            pending += [addr + link * JOINT_SIZE for link in links if link]
        self.add_region(root, max(seen) + JOINT_SIZE, "joint")

    def disassemble(self) -> list[str]:
        ends = {region.end for region in self.regions.values() if region.end < self.end}
        lines = []
        region = Region(self.start, "raw")
        for start, end in wave_symbols.spans(
            {self.start, *self.labels, *ends}, self.end
        ):
            if start in self.regions:
                region = self.regions[start]
            elif start >= region.end:
                region = Region(end, "raw")
            block = self.disassemble_block(start, end, region.kind)
            lines += wave_symbols.label(self.labels.get(start), block)
        return lines

    def disassemble_block(self, start: int, end: int, kind: str) -> list[str]:
        macros = {}
        if kind == "dl":
            macros = wave_gfx.disassemble(self.read(start, end - start), self.pointer)

        lines = []
        size = LINE_SIZES.get(kind, DEFAULT_LINE_SIZE)
        for addr in range(start, end, size):
            chunk = self.read(addr, min(size, end - addr))
            line = f"    /* {self.rom(addr):X} {addr:08X} */ "
            line += self.directive(kind, addr, chunk)
            if macro := macros.get(addr - start):
                line += f"  # {macro}"
            lines.append(line)
        return lines

    def directive(self, kind: str, addr: int, chunk: bytes) -> str:
        # A label can cut a line short, which leaves it to the .byte fallback.
        match kind, len(chunk):
            case "dl", 8:
                w0, w1 = struct.unpack(">2I", chunk)
                arg = self.pointer(w1) if w0 >> 24 in POINTER_OPS else f"0x{w1:08X}"
                return f".word 0x{w0:08X}, {arg}"
            case "header", 4:
                return f".word {self.pointer(int.from_bytes(chunk))}"
            case "joint", 24:
                model, child, sibling, *keys = struct.unpack(">I2b9H", chunk)
                return (
                    f".word {self.pointer(model)}; .byte {child}, {sibling}; "
                    f".half {join_hex(keys, 4)}"
                )
            case "vtx", 16:
                halves = ", ".join(map(str, struct.unpack(">3hH2h", chunk[:12])))
                return f".half {halves}; .byte {join_hex(chunk[12:], 2)}"
            case "halves", size if size % 2 == 0:
                return f".half {join_hex(struct.unpack(f'>{size // 2}H', chunk), 4)}"
            case "raw", 4 if addr % 4 == 0:
                return f".word 0x{chunk.hex().upper()}"
            case _:
                return f".byte {join_hex(chunk, 2)}"

    def pointer(self, value: int) -> str:
        """Format a pointer as a symbol if it has one. The top four bits are flags."""
        addr = value & 0x0FFFFFFF
        flags = value - addr
        if addr in self.labels:
            return self.labels[addr] + offset_suffix(flags)

        for symbols in (self.symbols, *self.ref_symbols):
            nearest = max((a for a in symbols if a <= addr), default=None)
            if nearest is None:
                continue
            symbol = symbols[nearest]
            offset = addr - nearest
            if offset == 0 or (symbol.kind == "tex" and offset < TEXTURE_SIZE):
                return symbol.name + offset_suffix(offset + flags)
        return f"0x{value:08X}"
