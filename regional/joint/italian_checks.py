"""Original image and direct call checks shared by joint MAIN providers."""
import struct

from regional_lib import sha


def original(image, row):
    start = int(row['address'], 16) - struct.unpack_from('<I', image, 0x18)[0] + 0x800
    raw = image[start:start + row['size']]
    if start < 0x800 or len(raw) != row['size'] or sha(raw) != row['target_sha256']:
        raise ValueError('Original span mismatch: ' + row['name'])
    return raw


def check_call(code, offset, target):
    word, = struct.unpack_from('<I', code, offset)
    destination = 0x80000000 | ((word & 0x3ffffff) << 2)
    if word >> 26 != 3 or destination != target:
        raise ValueError('Original direct call does not reach ' + hex(target))


def check_named_call(obj, offset, callee):
    refs = [info for s in obj['sections'] if s['name'] == '.rel.text'
            for site, info in struct.iter_unpack('<II', s['data']) if site == offset]
    text, = (s['data'] for s in obj['sections'] if s['name'] == '.text')
    if (len(refs) != 1 or refs[0] & 255 != 4 or obj['symbols'][refs[0] >> 8]['name'] != callee
            or struct.unpack_from('<I', text, offset)[0] != 3 << 26):
        raise ValueError('Missing direct call relocation or nonzero addend: ' + callee)
