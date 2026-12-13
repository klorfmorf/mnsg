"""Segment type for a wave kept as binary, with labels at its symbols.

- { start: 0x816D50, type: wavebin, name: wave/stage_siro_0 }
"""

import sys
from pathlib import Path
from typing import TextIO

from splat.segtypes.common.databin import CommonSegDatabin
from splat.util import log

sys.path.append(str(Path(__file__).parent))
import wave_symbols


class N64SegWavebin(CommonSegDatabin):
    def write_asm_contents(self, rom_bytes: bytes, f: TextIO) -> None:
        start = self.vram_start
        end = start + self.rom_end - self.rom_start
        names = {addr: sym.name for addr, sym in wave_symbols.load_for(self).items()}
        for addr, name in names.items():
            if not start <= addr < end:
                log.error(f"{name}: 0x{addr:08X} is outside of the wave")

        path = self.bin_path()
        f.write(f"{self.get_section_asm_line()}\n\n")
        for addr, next_addr in wave_symbols.spans({start, *names}, end):
            offset = addr - start
            incbin = f'.incbin "{path}", 0x{offset:X}, 0x{next_addr - addr:X}'
            line = f"    /* {self.rom_start + offset:X} {addr:08X} */ {incbin}"
            block = wave_symbols.label(names.get(addr), [line])
            f.writelines(f"{line}\n" for line in block)
