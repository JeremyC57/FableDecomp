#!/usr/bin/env python3
"""claims_of.py ACCOUNT FILE_LIST CLAIMS [CLAIMS...] : which files of FILE_LIST (repository paths, one a line) the account holds.

The claims file is append-only and the newest line for an item wins, over both accounts (docs/COORDINATION.md section 2). Items are addresses and header
paths; the newest line is the one with the latest date, and of one date the one that stands last. A second CLAIMS file (the other branch's) adds the lines the
first one lacks. A row is held through its address: any file of FILE_LIST whose name ends with _<address>.cpp or _<address>_test.cpp.
Prints item, date and note of each hit. Exit 0: none, 1: some, 2: no claims could be read. First case: GEN_TICK_1, 2026-12-23."""
import re, sys
ITEM = re.compile(r'rebuild/include/[\w./+-]+\.h|(?<![0-9A-Za-z])(?:0x)?[0-9a-fA-F]{8}(?![0-9A-Za-z])')
def lines(paths):
    out, seen = [], set()
    for p in paths:
        for l in open(p, encoding='utf-8', errors='replace').read().splitlines():
            q = l.split('\t')
            if len(q) >= 5 and re.match(r'\d{4}-\d\d-\d\d$', q[0]) and l not in seen: seen.add(l); out.append(q + [''])
    return sorted(out, key=lambda q: q[0])   # stable: the order of the file within one date
def norm(x): return x if '/' in x else x.lower().replace('0x', '')
def newest(paths):
    new = {}
    for q in lines(paths):
        for x in ITEM.findall(q[2]): new[norm(x)] = q
    return new
def item(f):
    if f.startswith('rebuild/include/'): return f
    m = re.search(r'_([0-9a-f]{8})(?:_test)?\.cpp$', f); return m.group(1) if m else ''
def main(who, files, *paths):
    new = newest(paths)
    if not new: print('no claims could be read'); return 2
    hits = {i: new[i] for i in map(item, open(files).read().split('\n')) if i in new and new[i][1] == who and new[i][4].strip() == 'claimed'}
    for i, q in sorted(hits.items()): print('%s\t%s\t%s' % (i, q[0], q[5][:160]))
    return 1 if hits else 0
if __name__ == '__main__': sys.exit(main(*sys.argv[1:]))
