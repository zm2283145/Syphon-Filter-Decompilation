"""Content-pinned, input-aware research reservations; never awards matching credit.

Load evidence once for a batch. Version labels and RAM addresses alone do not
identify an input. Unknown identities remain blocking; foreign observations stay
visible without becoming reservations in a different executable or overlay bank.
"""
from dataclasses import dataclass, replace
import hashlib
import json
from pathlib import Path
import re


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def checked_hash(value):
    if not isinstance(value, str) or re.fullmatch('[0-9a-f]{64}', value) is None:
        raise ValueError('Expected a complete lowercase SHA256 input/content pin')
    return value


@dataclass(frozen=True)
class InputIdentity:
    kind: str
    sha256: str
    bank: str = ''
    load_address: int | None = None

    def __post_init__(self):
        checked_hash(self.sha256)
        if self.kind not in {'main', 'overlay'} or (self.kind == 'overlay') != bool(self.bank):
            raise ValueError('Main identities have no bank; overlay identities require an exact bank')
        if self.kind == 'overlay':
            if type(self.load_address) is not int or not 0 <= self.load_address < 2**32:
                raise ValueError('Overlay identity requires its authenticated load context')
        elif self.load_address is not None:
            raise ValueError('Main load context is part of the complete executable fingerprint')


def authenticate_input(path, expected_sha256, kind, bank='', load_address=None):
    identity = InputIdentity(kind, expected_sha256, bank, load_address)
    if sha256(Path(path).read_bytes()) != identity.sha256:
        raise ValueError(f'Original input fingerprint mismatch: {path}')
    return identity


@dataclass(frozen=True)
class Reservation:
    source: str
    pointer: str
    start: int
    size: int
    kind: str
    identity: InputIdentity | None
    evidence_sha256: str
    content_sha256: str | None = None
    diagnostic: str = ''
    lineage: tuple[tuple[str, str, str], ...] = ()

    def __post_init__(self):
        checked_hash(self.evidence_sha256)
        if self.content_sha256 is not None:
            checked_hash(self.content_sha256)
        if type(self.start) is not int or type(self.size) is not int or not 0 <= self.start < 2**32 or self.size <= 0:
            raise ValueError('Reservation requires a uint32 address and positive byte extent')

    @property
    def end(self):
        return self.start + self.size


def pointer_ancestors(document, pointer):
    """The legacy collector wrapped each complete document in one outer list."""
    value, ancestors = [document], []
    for token in pointer.strip('/').split('/') if pointer else []:
        if isinstance(value, dict):
            ancestors.append(value)
        token = token.replace('~1', '/').replace('~0', '~')
        value = value[int(token)] if isinstance(value, list) else value[token]
    if isinstance(value, dict):
        ancestors.append(value)
    return ancestors


def declared_identity(ancestors, address_field, identities, companion=None):
    prototype = address_field.startswith('prototype')
    leaf = ancestors[-1]
    for node in reversed(ancestors):
        digest, bank, load = None, '', None
        own_config_row = any(isinstance(node.get(key), list) and any(leaf is value for value in node[key])
                             for key in ['functions', 'external_functions', 'global_symbols'])
        own_overlay_row = leaf is node or any(
            isinstance(node.get(key), list) and any(leaf is value for value in node[key])
            for key in ['code', 'data', 'unclassified'])
        if prototype:
            digest = node.get('prototype_exe_sha256') if own_config_row else None
            if digest is None and own_config_row and companion is not None and 'original_executable_sha256' in node:
                if companion.get('retail_exe_sha256') == node['original_executable_sha256']:
                    digest = companion.get('prototype_exe_sha256')
        else:
            review = node.get('review')
            if own_config_row and isinstance(review, dict):
                digest = review.get('executable_sha256')
            if digest is None and own_config_row:
                digest = node.get('original_executable_sha256')
            if digest is None and node.get('mode') == 'probe-only' and leaf is node.get('target'):
                original = node.get('input')
                if isinstance(original, dict):
                    digest = original.get('sha256')
            if digest is None and own_overlay_row and 'load_address' in node and 'id' in node and 'input' in node:
                digest, bank = node.get('file_sha256'), node['id']
                value = node['load_address']
                load = int(value, 0) if isinstance(value, str) else value
        if digest is not None:
            checked_hash(digest)
            matches = [i for i in identities if i.sha256 == digest and i.bank == bank and i.load_address == load]
            return matches[0] if len(matches) == 1 else None
        # A scoped version is not allowed to inherit another version's baseline
        # executable pin, even when the file records that baseline at its root.
        if 'version' in node:
            return None
    return None


def resolve_legacy(row, document, evidence_sha256, identities, companion=None):
    ancestors = pointer_ancestors(document, row['pointer'])
    leaf = ancestors[-1]
    field = row['address_field']
    observed = int(leaf[field], 0) if isinstance(leaf[field], str) else leaf[field]
    if type(observed) is not int or observed != int(row['address'], 16):
        raise ValueError('Pinned evidence pointer/address differs from the frozen observation')
    identity = declared_identity(ancestors, field, identities, companion)
    size = max([row['size']] + [v for k, v in row['size_fields']])
    kind, content_pin = 'unknown', None
    # These are typed fields of a matching configuration, not interchangeable
    # scalar maxima from two different builds or a claim about ELF padding.
    configuration = next((a for a in ancestors if 'original_executable_sha256' in a
                          and isinstance(a.get('functions'), list)), None)
    if configuration is not None:
        if any(leaf is value for value in configuration['functions']):
            size = leaf.get('prototype_size', leaf['size']) if field == 'prototype' else leaf['size']
            kind = 'recovered-c' if leaf.get('target_sha256') else 'unknown'
            content_pin = leaf.get('prototype_target_sha256' if field == 'prototype' else 'target_sha256')
        elif any(leaf is value for value in configuration.get('external_functions', [])):
            kind = 'reference'
        elif any(leaf is value for value in configuration.get('global_symbols', [])):
            kind = 'data-binding'
    for ancestor in ancestors:
        if 'file_sha256' in ancestor and 'load_address' in ancestor:
            for role in ['code', 'data', 'unclassified']:
                if any(leaf is value for value in ancestor.get(role, [])):
                    kind = 'scope-' + role
                    content_pin = leaf.get('sha256')
    return Reservation(row['path'], row['pointer'] + '/' + field, int(row['address'], 16),
                       size, kind, identity, evidence_sha256, content_sha256=content_pin,
                       diagnostic='' if identity else 'Input identity is not authenticated by this evidence',
                       lineage=((row['path'], row['pointer'], evidence_sha256),))


def resolve_reference(row, wrapper_data, wrapper_pin, reference_data, reference_pin, identities):
    """Resolve a scalar observation's pinned citation, not its author's input."""
    for data, pin in [(wrapper_data, wrapper_pin), (reference_data, reference_pin)]:
        if sha256(data) != checked_hash(pin):
            raise ValueError('Reference lineage content pin mismatch')
    wrapper, reference = json.loads(wrapper_data), json.loads(reference_data)
    observation = pointer_ancestors(wrapper, row['pointer'])[-1]
    path = observation['metadata_path'].replace('\\', '/')
    pins = {p['sha256'] for p in wrapper['pins']
            if p['path'].replace('\\', '/') == path or p['path'].replace('\\', '/').endswith('/' + path)}
    if pins != {reference_pin}:
        raise ValueError('Reference lineage does not name one unambiguous content pin')
    wrapper_address = int(observation['address'], 0) if isinstance(observation['address'], str) else observation['address']
    if wrapper_address != int(row['address'], 16) or observation['size'] != row['size']:
        raise ValueError('Frozen wrapper observation differs from its pinned source')
    if max([row['size']] + [v for k, v in row['size_fields']]) != observation['size']:
        raise ValueError('Additional MAX extent requires its own reference lineage')
    leaf = pointer_ancestors(reference, observation['pointer'])[-1]
    if leaf[observation['size_field']] != observation['size']:
        raise ValueError('Referenced range extent differs from its scalar citation')
    cited = dict(row, pointer=observation['pointer'], address_field=observation['address_field'])
    result = resolve_legacy(cited, reference, reference_pin, identities)
    return replace(result, pointer=row['pointer'] + '/' + row['address_field'],
                   evidence_sha256=wrapper_pin,
                   lineage=((row['path'], row['pointer'], wrapper_pin),
                            (path, observation['pointer'], reference_pin)))


class _Node:
    def __init__(self, rows):
        self.center = sorted(r.start for r in rows)[len(rows)//2]
        left, right, crossing = [], [], []
        for row in rows:
            (left if row.end <= self.center else right if row.start > self.center else crossing).append(row)
        self.starts = sorted(crossing, key=lambda r: r.start)
        self.ends = sorted(crossing, key=lambda r: r.end, reverse=True)
        self.left = _Node(left) if left else None
        self.right = _Node(right) if right else None

    def overlaps(self, start, end):
        if end <= self.center:
            for row in self.starts:
                if row.start >= end:
                    break
                yield row
            if self.left:
                yield from self.left.overlaps(start, end)
        elif start > self.center:
            for row in self.ends:
                if row.end <= start:
                    break
                yield row
            if self.right:
                yield from self.right.overlaps(start, end)
        else:
            yield from self.starts
            if self.left:
                yield from self.left.overlaps(start, end)
            if self.right:
                yield from self.right.overlaps(start, end)


class ReservationIndex:
    def __init__(self, identities):
        self.identities = frozenset(identities)
        self._sources, self._pins, self._tree = {}, {}, None
        self.documents_parsed = 0

    def replace(self, source, records, pin):
        checked_hash(pin)
        records = tuple(records)
        if any(r.source != source or r.evidence_sha256 != pin for r in records):
            raise ValueError('Reservation/source content pin mismatch')
        self._sources[source], self._pins[source] = records, pin
        self._tree = None

    def invalidate(self, source, diagnostic):
        self._sources[source] = tuple(replace(r, identity=None, kind='unknown',
                                               diagnostic=diagnostic)
                                      for r in self._sources.get(source, ()))
        self._pins.pop(source, None)
        self._tree = None

    def refresh_legacy(self, source, data, expected_pin, rows, companion=None):
        """Changed/missing pins revoke cached identity, never retain clearance."""
        try:
            checked_hash(expected_pin)
            if sha256(data) != expected_pin:
                raise ValueError('Evidence content pin mismatch')
            rows = list(rows)
            companion_key, companion_data = '', None
            if companion is not None:
                companion_data, companion_key = companion
                checked_hash(companion_key)
                if sha256(companion_data) != companion_key:
                    raise ValueError('Companion evidence content pin mismatch')
            rows_key = sha256(json.dumps(rows, sort_keys=True).encode())
            key = (expected_pin, companion_key, rows_key)
            if self._pins.get(source) == key:
                return False
            companion_document = json.loads(companion_data) if companion_data is not None else None
            document = json.loads(data)
            records = [resolve_legacy(r, document, expected_pin, self.identities, companion_document) for r in rows]
            self.replace(source, records, expected_pin)
        except (ValueError, KeyError, IndexError, TypeError) as error:
            self.invalidate(source, 'Evidence cannot be resolved; identity revoked')
            raise ValueError(f'Cannot resolve pinned evidence {source}: {error}') from error
        self.documents_parsed += 1
        self._pins[source] = key
        return True

    def query(self, identity, start, size):
        if identity not in self.identities:
            raise ValueError('Requested input must be authenticated before lookup')
        if type(start) is not int or type(size) is not int or not 0 <= start < start+size <= 2**32:
            raise ValueError('Query must be a nonempty uint32 address interval')
        if self._tree is None:
            rows = [r for source in self._sources.values() for r in source]
            self._tree = _Node(rows) if rows else None
        result = {key: [] for key in ['same_input', 'unknown_input', 'foreign_input', 'references', 'code_scopes']}
        for row in self._tree.overlaps(start, start+size) if self._tree else []:
            key = ('unknown_input' if row.identity is None else 'foreign_input' if row.identity != identity
                   else 'references' if row.kind == 'reference' else 'code_scopes'
                   if row.kind == 'scope-code' else 'same_input')
            result[key].append(row)
        result['blocked'] = bool(result['same_input'] or result['unknown_input'])
        return result
