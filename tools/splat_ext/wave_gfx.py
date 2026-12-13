"""F3DEX display list disassembly with pygfxd."""

from collections.abc import Callable

import pygfxd
from pygfxd import GfxdArgType, GfxdCap, GfxdEndian, GfxdMacroId

COMMAND_SIZE = 8

POINTER_ARGS = {
    GfxdArgType.Cimg,
    GfxdArgType.Dl,
    GfxdArgType.Lightptr,
    GfxdArgType.Lightsn,
    GfxdArgType.Lookatptr,
    GfxdArgType.Mtxptr,
    GfxdArgType.Timg,
    GfxdArgType.Tlut,
    GfxdArgType.Vpptr,
    GfxdArgType.Vtxptr,
    GfxdArgType.Zimg,
}


def for_each_macro(data: bytes, visit: Callable[[], None]) -> None:
    def on_macro() -> int:
        visit()
        return 0

    pygfxd.gfxd_target(pygfxd.gfxd_f3dex)
    pygfxd.gfxd_endian(GfxdEndian.big, 4)
    pygfxd.gfxd_input_buffer(data)
    pygfxd.gfxd_macro_fn(on_macro)

    # pygfxd's state is global: restore the defaults for splat's gfx segments.
    pygfxd.gfxd_disable(GfxdCap.stop_on_invalid)
    pygfxd.gfxd_disable(GfxdCap.stop_on_end)
    pygfxd.gfxd_execute()
    pygfxd.gfxd_enable(GfxdCap.stop_on_invalid)
    pygfxd.gfxd_enable(GfxdCap.stop_on_end)


def valid_commands(data: bytes) -> set[int]:
    """Return the offsets of the valid commands in `data`."""
    offsets = set()

    def visit() -> None:
        if pygfxd.gfxd_macro_id() != GfxdMacroId.Invalid:
            start = pygfxd.gfxd_macro_offset()
            size = pygfxd.gfxd_macro_packets() * COMMAND_SIZE
            offsets.update(range(start, start + size, COMMAND_SIZE))

    for_each_macro(data, visit)
    return offsets


def disassemble(data: bytes, format_pointer: Callable[[int], str]) -> dict[int, str]:
    """Return the macros in `data` by the offset of their first command."""
    offsets = []

    def print_arg(index: int) -> None:
        if pygfxd.gfxd_arg_type(index) in POINTER_ARGS:
            _, addr, _ = pygfxd.gfxd_arg_value(index)
            pygfxd.gfxd_puts(format_pointer(addr))
        else:
            pygfxd.gfxd_arg_dflt(index)

    def visit() -> None:
        offsets.append(pygfxd.gfxd_macro_offset())
        pygfxd.gfxd_macro_dflt()
        pygfxd.gfxd_puts("\n")

    # 512 characters per command is plenty.
    output = pygfxd.gfxd_output_buffer(bytes(len(data) // COMMAND_SIZE * 512))
    pygfxd.gfxd_arg_fn(print_arg)
    for_each_macro(data, visit)
    pygfxd.gfxd_arg_fn(None)

    macros = pygfxd.gfxd_buffer_to_string(output).splitlines()
    return dict(zip(offsets, macros, strict=True))
