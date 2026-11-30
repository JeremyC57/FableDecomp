#!/usr/bin/env python3
"""mapeq522.py <b>: R521-1 object test, symbol half (gate505 gives the section half): per RENAME_MAP row, the old name is UNDEF in the
HEAD object and absent from the new one, the new name is UNDEF in the new object and absent from HEAD's, and the full llvm-nm
(name, kind) lists are equal once the map is applied. Stand-in check: no DEFINED symbol in either object embeds an old name."""
import sys, os, subprocess, glob
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); b = sys.argv[1]; B = f'{W}/batches/{b}'
rows = [l.rstrip('\n').split('\t') for l in list(open(B + '/RENAME_MAP.tsv'))[1:] if l.strip()]
def nm(o):
    out = subprocess.run(['llvm-nm', o], capture_output=True, text=True).stdout.splitlines()
    return sorted((l[11:], l[9]) for l in out if len(l) > 11)
for a in sorted({r[0] for r in rows}):
    m = {r[2]: r[3] for r in rows if r[0] == a}
    h = nm(glob.glob(f'{W}/work/wd_{b}h/*/*/{a}/{a}.obj')[0]); n = nm(glob.glob(f'{W}/work/wd_{b}n/*/*/{a}/{a}.obj')[0])
    hd, nd = dict(h), dict(n); ok = True; notes = []
    for o, nw in m.items():
        if hd.get(o) != 'U' or o in nd or nd.get(nw) != 'U' or nw in hd: ok = False; notes.append(f'{o}: H={hd.get(o)} N={nd.get(o)}; {nw}: H={hd.get(nw)} N={nd.get(nw)}')
        for s, k in h + n:
            if k not in 'Uw' and o in s and s != o: ok = False; notes.append('embeds ' + s)
    eq = sorted((m.get(s, s), k) for s, k in h) == n
    print(a, 'UNDEF_ONLY' if ok else 'NOT_UNDEF_ONLY', 'NM_EQUAL_UNDER_MAP' if eq else 'NM_DIFF', len(h), len(n), '; '.join(notes), sep='\t')
