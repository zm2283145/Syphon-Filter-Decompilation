"""Exercise the slot-only prototype API and generation-tagged retail handles."""
import ctypes

import pytest


@pytest.mark.parametrize("prototype", [False, True], ids=["retail", "prototype"])
def test_text_noise_handles(request, guest_globals, prototype):
    library = request.getfixturevalue("prototype_native" if prototype else "native")
    base = 0x80120BE0 if prototype else 0x80120A98
    entry = 0x80085118 if prototype else 0x800861AC
    limit = 50 if prototype else 40
    generation = 0xA3
    dispatch = library.sf_recovered_callbacks
    dispatch.argtypes = [ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32),
                         ctypes.POINTER(ctypes.c_uint32)]
    for slot in (0, limit - 1, limit, 255):
        record = base + slot * 28
        for tag in (generation, generation - 1):
            handle = (tag << 8) | slot
            valid = slot < limit and (prototype or tag == generation)
            initial = bytearray(range(28))
            initial[21] = generation
            for enabled, previous in ((0, 0xEF), (1, 0xA2), (0x83, 0x24)):
                initial[20] = previous
                expected = bytearray(initial)
                if valid:
                    expected[20] = (previous | 4) if enabled else (previous & 0xFB)
                for call in ("native", "guest", "dispatch"):
                    ctypes.memmove(record, bytes(initial), len(initial))
                    if call == "dispatch":
                        words = (ctypes.c_uint32 * 2)(handle, enabled)
                        result = ctypes.c_uint32(0xDEADBEEF)
                        assert dispatch(entry, 2, words, ctypes.byref(result)) == 1
                        actual = result.value
                    else:
                        setter = getattr(library, ("sf_" if call == "guest" else "") + "TextStringMakeNoise")
                        actual = setter(handle, enabled)
                    assert actual == (expected[20] if valid else enabled)
                    assert ctypes.string_at(record, 28) == expected
            if not prototype:
                for lookup in (library.SfTextLookupStringHandle, library.sf_SfTextLookupStringHandle):
                    lookup.restype = ctypes.c_uint32
                    assert lookup(handle) == (record if valid else 0)

@pytest.mark.parametrize("build, entry, size, base, limit", [
    ("retail-1.0", 0x800861AC, 92, 0x80120A98, 40),
    ("prototype-1998-11-11", 0x80085118, 96, 0x80120BE0, 50),
])
def test_original_string_handle_accesses(build, entry, size, base, limit):
    import json
    from pathlib import Path
    from compare_builds import exe_info
    from mips_leaf import execute

    root = Path(__file__).resolve().parents[1]
    image = root / "analysis" / build / "extracted/SCUS_942.40"
    if not image.is_file():
        pytest.skip("Local game image required")
    exe = exe_info(image)
    manifest = json.loads((root / "config/recovered_functions.json").read_text())
    retail = build == "retail-1.0"
    assert exe["sha256"] == manifest["retail_exe_sha256" if retail else "prototype_exe_sha256"]
    offset = entry - exe["load"]
    code = exe["data"][offset:offset + size]
    lookup = 0x80083584
    offset = lookup - exe["load"]
    regions = {lookup: exe["data"][offset:offset + 68]} if retail else {}
    for slot, generation in [(0, 1), (limit - 1, 1), (limit - 1, 2), (limit, 1), (255, 1)]:
        record = base + 28 * slot
        for enabled in (0, 1, 255):
            data = bytearray(range(28))
            data[21] = 1
            expected = bytearray(data)
            valid = slot < limit and (not retail or generation == 1)
            if valid:
                expected[20] = (data[20] | 4) if enabled else (data[20] & 0xFB)
            accesses = []
            result, _ = execute(code, entry, [(generation << 8) | slot, enabled],
                                data, record, code_regions=regions, stack_pointer=0x10100,
                                data_regions={0x10000: bytearray(256)}, access_log=accesses)
            assert data == expected
            assert result == (expected[20] if valid else enabled)
            assert (("read", record + 21, 1) in accesses) == retail

@pytest.mark.parametrize("prototype", [False, True], ids=["retail", "prototype"])
def test_speed_and_chained_length(request, guest_globals, prototype):
    import json
    import struct
    from pathlib import Path
    from compare_builds import exe_info
    from mips_leaf import execute

    library = request.getfixturevalue("prototype_native" if prototype else "native")
    dispatch = library.sf_recovered_callbacks
    dispatch.argtypes = [ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_uint32),
                         ctypes.POINTER(ctypes.c_uint32)]
    root = Path(__file__).resolve().parents[1]
    build = "prototype-1998-11-11" if prototype else "retail-1.0"
    path = root / "analysis" / build / "extracted/SCUS_942.40"
    exe = exe_info(path) if path.is_file() else None
    if exe:
        config = json.loads((root / "config/recovered_functions.json").read_text())
        assert exe["sha256"] == config["prototype_exe_sha256" if prototype else "retail_exe_sha256"]
    base = 0x80120BE0 if prototype else 0x80120A98
    low_half = ctypes.c_uint16.from_address(0x8000000C)
    old_half = low_half.value
    try:
        low_half.value = 0x23AC
        for name, entry, size in [
            ("TextSetStringSpeed", 0x800850D4 if prototype else 0x8008616C, 68 if prototype else 64),
            ("TextStringLength", 0x80085268 if prototype else 0x800862DC, 100 if prototype else 112),
        ]:
            for handle in (0x7700, 0x7600, 0x7732):
                for argument in ((0, 0xF123) if name == "TextSetStringSpeed" else (0, 1, -1)):
                    initial = bytearray(28 * 51)
                    initial[21] = 0x77
                    struct.pack_into("<H", initial, 22, 0x8123)
                    struct.pack_into("<H", initial, 12, 0xFF80)
                    struct.pack_into("<I", initial, 24, base + 28)
                    struct.pack_into("<H", initial, 40, 0x402)
                    expected = initial.copy()
                    valid = handle == 0x7700 or (prototype and handle == 0x7600)
                    if name == "TextSetStringSpeed":
                        value = 0x8123 if valid else 0
                        if valid:
                            struct.pack_into("<H", expected, 22, argument)
                    elif valid:
                        value = 0x10382 if argument else 0xFF80
                    else:
                        value = 0x23AC if prototype and not argument else 0
                    if exe:
                        offset = entry - exe["load"]
                        lookup = 0x80083584 - exe["load"]
                        code_regions = {} if prototype else {0x80083584: exe["data"][lookup:lookup + 68]}
                        ram = bytearray(32)
                        struct.pack_into("<H", ram, 12, low_half.value)
                        memory = initial.copy()
                        result, _ = execute(exe["data"][offset:offset + size], entry, [handle, argument],
                                            memory, base, stack_pointer=0x10100, code_regions=code_regions,
                                            data_regions={0: ram, 0x10000: bytearray(256)})
                        assert result == value and memory == expected
                    for api in (name, "sf_" + name, "dispatch"):
                        ctypes.memmove(base, bytes(initial), len(initial))
                        if api == "dispatch":
                            args = (ctypes.c_uint32 * 2)(handle, argument)
                            out = ctypes.c_uint32()
                            assert dispatch(entry, 2, args, ctypes.byref(out)) == 1
                            actual = out.value
                        else:
                            actual = getattr(library, api)(handle, argument)
                        assert actual == value
                        assert ctypes.string_at(base, len(initial)) == expected
    finally:
        low_half.value = old_half
