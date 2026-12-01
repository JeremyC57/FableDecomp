#!/usr/bin/env python3
"""mkunit.py <unitdir> <paydir> <rowsdir> <addr>...: a land_scripted run dir: rows.txt, rows/<a>.cpp (the new sources), orig/<a>.cpp and
orig/<a>_test.cpp (the landed HEAD files, from the catalog), head/payload.json (the HEAD payloads of the rows, merged, without oracle).
Repo root, python3 -I -B. TSV files (SELF_SYMBOLS, RESULTS, UNITS, TABLE_CHANGES ...) are written by hand."""
import sys, os, re, json, shutil
U, P, RW = sys.argv[1:4]; addrs = sys.argv[4:]
for d in ('rows', 'orig', 'head'): os.makedirs(U + '/' + d, exist_ok=True)
bc = open('rebuild/build_candidates.ps1', encoding='utf-8-sig', errors='replace').read(); cat = {}
for m in re.finditer(r"\[pscustomobject\]@\{(.*?)\n\s*\}", bc, re.S):
    d = dict(re.findall(r"(\w+) = '([^']*)'", m.group(1)))
    if 'Address' in d: cat[d['Address'].lower()] = d
merged = None
for a in addrs:
    shutil.copy(f'{RW}/{a}.cpp', f'{U}/rows/{a}.cpp')
    d = cat[a]; shutil.copy('rebuild/src/compiled/' + d['Source'], f'{U}/orig/{a}.cpp')
    if d.get('TestSource'): shutil.copy('rebuild/tests/' + d['TestSource'], f'{U}/orig/{a}_test.cpp')
    j = json.load(open(f'{P}/head/{a}/payload.json'))
    if merged is None: merged = j
    else: merged['result']['authored'] += j['result']['authored']
json.dump(merged, open(U + '/head/payload.json', 'w'), indent=1)
open(U + '/rows.txt', 'w').write(''.join(a + '\n' for a in addrs)); print('UNIT_OK', U, len(addrs))
