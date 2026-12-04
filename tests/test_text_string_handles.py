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
