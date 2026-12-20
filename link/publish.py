"""Publish link-aware objdiff views after the normal matching/provenance checks.

The audited links are evidence of completion. The raw reports remain the source
of the code inventory and its match status. Never edit those reports in place.
"""
import argparse
from copy import deepcopy
import json
from pathlib import Path
import shutil
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from link import us_evidence as us
from tools.bytematch import validate_report


def linked_measures(measures, code, data, units):
    for field, value in (('code', code), ('data', data), ('units', units)):
        total = int(measures.get('total_' + field, 0))
        if not 0 <= value <= total:
            raise ValueError('Invalid linked ' + field + ' count')
        measures['complete_' + field] = value if field == 'units' else str(value)
        if field != 'units':
            measures['complete_' + field + '_percent'] = 100 * value / total if total else 100.0


def finish(unit, linked):
    m = unit['measures']
    unit['metadata']['complete'] = linked
    sizes = [int(m.get('total_' + kind, 0)) if linked else 0 for kind in ('code', 'data')]
    linked_measures(m, *sizes, int(linked))
    return unit


def data_unit(name, size, section, source, categories, linked):
    m = dict(total_data=str(size), matched_data=str(size), matched_data_percent=100.0,
             matched_code_percent=100.0, matched_functions_percent=100.0,
             fuzzy_match_percent=100.0, total_units=1)
    return finish(dict(name=name, measures=m, metadata=dict(
        source_path=source, progress_categories=categories),
        sections=[dict(name=section, size=str(size), fuzzy_match_percent=100.0, metadata={})]), linked)


def us_units(version, units):
    spans = us.linked_spans(version)
    if {u['name'] for u in units} != set(spans) or len(units) != len(spans):
        raise ValueError('US link inventory and objdiff units differ')
    for u in units:
        name = u['name']
        m = u['measures']
        code, data = (int(m.get('total_' + k, 0)) for k in ('code', 'data'))
        ranges = spans[name]
        if ranges == [(0, code + data)]:
            yield finish(u, True)
            continue
        # The switchable image excludes alignment after four SDK arrays.
        # Split the matched section into a linked prefix and matched-only tail.
        if (code or len(ranges) != 1 or ranges[0][0] != 0 or
                not 0 < ranges[0][1] < data or int(m['matched_data']) != data or
                len(u['sections']) != 1 or int(u['sections'][0]['size']) != data):
            raise ValueError('Unrecognized partial link for ' + name)
        prefix = ranges[0][1]
        meta = u['metadata']
        for suffix, size in [('', prefix), ('__alignment', data - prefix)]:
            yield data_unit(name + suffix, size, u['sections'][0]['name'],
                            meta['source_path'], meta['progress_categories'], not suffix)


def totals(m, units, add_data=False):
    def total(key):
        return sum(int(u['measures'].get(key, 0)) for u in units)

    # Neither a new category nor a split data section may alter code credit.
    for key in ('total_code', 'matched_code', 'total_functions', 'matched_functions'):
        if int(m.get(key, 0)) != total(key):
            raise ValueError('Unexpected change in ' + key)
    for key in ('total_data', 'matched_data'):
        if not add_data and int(m.get(key, 0)) != total(key):
            raise ValueError('Unexpected change in ' + key)
        m[key] = str(total(key))
    if int(m['total_data']):
        m['matched_data_percent'] = 100 * int(m['matched_data']) / int(m['total_data'])
    m['total_units'] = len(units)
    linked_measures(m, total('complete_code'), total('complete_data'), total('complete_units'))


def pal_data(version, providers):
    # Bound the inventory independently of how much has been linked. The
    # load address and start of the startup clear loop come from the ELF
    # audit, and regional/versions.json supplies the text limits and GP.
    from link.pal_evidence import initialized_ranges
    for section, (start, end) in initialized_ranges(version).items():
        def gap(lo, hi):
            return finish(dict(name=f'main_data/__unverified_{lo:08X}',
                measures=dict(total_data=str(hi-lo), matched_data='0',
                    matched_data_percent=0.0, matched_code_percent=100.0,
                    matched_functions_percent=100.0, total_units=1),
                sections=[dict(name=section, size=str(hi-lo), metadata={})],
                metadata=dict(source_path='src/data', progress_categories=['core', 'main_data'])), False)

        cursor = start
        for p in providers:
            if p['section'] != section:
                continue
            if not cursor <= p['address'] < p['address'] + p['size'] <= end:
                raise ValueError('PAL data overlaps another provider or falls outside its section')
            if p['address'] > cursor:
                yield gap(cursor, p['address'])
            yield data_unit('main_data/' + p['name'], p['size'], section,
                            p['source_path'], ['core', 'main_data'], True)
            cursor = p['address'] + p['size']
        if cursor < end:
            yield gap(cursor, end)


def publish_view(version, original):
    report = deepcopy(original)
    summary = {}
    additional_data = False
    if version in (us.US, us.REV1):
        report['units'] = list(us_units(version, report['units']))
        summary['switched_elf_sha256'] = us.IMAGE_SHA256
        summary['identity_source'] = us.US
    else:
        from link import pal_evidence as pal
        names = pal.linked_units(version)
        summary = dict(pal.link_stats(version))
        for u in report['units']:
            finish(u, u['name'] in names)
        if names:
            if (names - {u['name'] for u in report['units']} or
                    len(names) != summary['linked_units'] or
                    sum(int(u['measures']['complete_code']) for u in report['units'])
                    != summary['linked_unit_bytes']):
                raise ValueError('PAL link evidence and report units differ')
            providers = pal.initialized_data(version)
            if sum(p['size'] for p in providers) != summary['data']:
                raise ValueError('Invalid PAL initialized provider total')
            additional_data = True
            report['categories'].append(dict(id='main_data',
                name='Initialized MAIN data including unverified gaps', measures={}))
            report['units'].extend(pal_data(version, providers))
    units = report['units']
    if len({u['name'] for u in units}) != len(units):
        raise ValueError('Duplicate unit in published report')
    totals(report['measures'], units, additional_data)
    for category in report['categories']:
        group = [u for u in units if category['id'] in u['metadata']['progress_categories']]
        totals(category['measures'], group, additional_data)
    validate_report(report)
    return report, summary


def prepare(version):
    builds = ROOT / 'local/build/bytematch'
    primary = us.US if version == us.REV1 else version
    table = 'config' if primary == us.US else 'regional'
    stage = builds / primary
    canonical = ROOT / table / 'progress' / primary / 'report.json'
    raw = (stage / 'report.json').read_bytes().replace(b'\r\n', b'\n')
    if raw != canonical.read_bytes().replace(b'\r\n', b'\n'):
        raise ValueError('Run matching and provenance verification before publishing')
    if version == us.REV1:
        # Both discs were audited against the same switched image. Retain
        # the separate smaller regional C proof as an independent CI gate.
        evidence = ROOT / 'regional/progress' / version / 'report.json'
        if (builds / version / 'report.json').read_bytes() != evidence.read_bytes().replace(b'\r\n', b'\n'):
            raise ValueError('Missing independent Rev1 report verification')
    report, summary = publish_view(version, json.loads(raw))
    out = builds / version / 'linked'
    out.mkdir(parents=True, exist_ok=True)
    for name, value in [('report.json', report), ('link-scope.json', summary)]:
        (out / name).write_text(json.dumps(value, separators=(',', ':')) + '\n', encoding='utf8', newline='\n')
    shutil.copyfile(stage / 'functional.json', out / 'functional.json')
    print(version, json.dumps(report['measures'], sort_keys=True))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--version', required=True,
        choices=json.loads((ROOT / 'config/bytematch.json').read_bytes())['versions'])
    prepare(parser.parse_args().version)
