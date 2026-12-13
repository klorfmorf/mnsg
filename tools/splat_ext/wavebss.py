"""Segment type for the buffers at the end of a wave.

- { start: 0xE2AE80, type: wavebss, name: wave/goemon_model, vram: 0x900B950 }
"""

import sys
from pathlib import Path

from splat.segtypes.common.bss import CommonSegBss
from splat.util import options

sys.path.append(str(Path(__file__).parent))
import wave_symbols


class N64SegWavebss(CommonSegBss):
    def out_path(self) -> Path:
        return options.opts.data_path / self.dir / f"{self.name}.bss.s"

    def should_scan(self) -> bool:
        return False

    def should_split(self) -> bool:
        return self.extract

    def split(self, rom_bytes: bytes) -> None:
        start = self.vram_start
        end = start + self.parent.bss_size
        names = {
            addr: symbol.name
            for addr, symbol in wave_symbols.load_for(self).items()
            if start <= addr < end
        }

        # Other overlays may refer to the start by splat's generated name.
        lines = [f"dlabel D_{start:08X}_{self.rom_start:X}"]
        for addr, next_addr in wave_symbols.spans({start, *names}, end):
            space = f"    /* {addr:08X} */ .space 0x{next_addr - addr:X}"
            lines += wave_symbols.label(names.get(addr), [space])
        wave_symbols.write_asm(self, lines)
