"""Italian SDK calls into shared text sections and composite inventory intervals."""
from regional_lib import sha
from main_data import extract
from italian_checks import original

SECTION_CALLS = {
    'SetDrawTPage': ('iEGSDisplaySort', 1292),
    'SetTransMatrix': ('ShadowCalculateFootprint', 720),
    'OuterProduct12': ('EGSGeometry_FaceGetNonUnitNormal', 196),
    'OuterProduct0': ('EGSMathINT_SolveLinear2VectorEquationForParameters', 28),
    'ApplyTransposeMatrixLV': ('EGSGeometry_ReverseTransformVector', 16),
}


def confirm_interval(source, address, size, sdk, retail, image):
    """Prove the full provisional span even where it includes subsequent exports."""
    start = int(source['address'], 16)
    rows = sorted((r for r in sdk if start <= int(r['address'], 16) < start + size),
                  key=lambda r: int(r['address'], 16))
    offset = 0
    for entry in rows:
        pos = int(entry['address'], 16)
        local = dict(entry, address=hex(address + offset))
        if pos != start + offset or original(retail, entry) != original(image, local):
            raise ValueError('Discontinuous SDK interval: ' + source['name'])
        offset += entry['size']
    if offset != size or not rows or rows[0] != source:
        raise ValueError('Incomplete SDK interval: ' + source['name'])


def section_payload(obj, source, address, sdk, retail, image):
    """Each named export must own an exact, non-overlapping portion of one complete module."""
    text, = (s for s in obj.sections.values() if s.name == '.text')
    full = bytes(text.data)
    rows = sorted((r for r in sdk if r['library'] == source['library'] and r['module'] == source['module']),
                  key=lambda r: int(r['address'], 16))
    start = int(rows[0]['address'], 16)
    region = address - (int(source['address'], 16) - start)
    if (text.patches or obj.xrefs or len(obj.xdefs) != len(rows)
            or retail.count(full) != 1 or image.count(full) != 1
            or extract(retail, start, len(full)) != full or extract(image, region, len(full)) != full):
        raise ValueError('Unconfirmed SDK section: ' + source['module'])
    offset = 0
    payload = None
    for row in rows:
        chunk = full[offset:offset + row['size']]
        if (row['symbol'] != row['name'] or int(row['address'], 16) != start + offset
                or (row['symbol'], text.id, offset) not in obj.xdefs.values()
                or len(chunk) != row['size'] or sha(chunk) != row['target_sha256']):
            raise ValueError('Invalid SDK export or extent: ' + row['name'])
        if row == source:
            payload = chunk
        offset += len(chunk)
    if offset != len(full) or payload is None:
        raise ValueError('Incomplete SDK section accounting')
    return payload
