#!/usr/bin/env python3
"""apply_edits.py [--check] [--names-later] GROUP|ADDRESS ... : applies the patches of this folder to the checkout you stand in (repo root). Stands alone: needs only this folder and git.
  G00_HEADERS             the three new shared headers (before every RESLOT group)
  G01_RESLOT_01 ...       all rows of a group; or single row addresses; `list` prints the groups
A row whose file changed since the proof is patched when the patch still fits, and named. A row is left alone, with the reason, when the patch does not fit, when the headers it needs are missing, or when a function that its class table now names still
has the old name in the checkout (PROVEN.tsv names_first; --names-later applies it anyway, for a kit that respells those rows too). --check changes nothing. Exit 1 when a row was left alone."""
import csv, glob, hashlib, os, re, subprocess, sys
ME = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); args = [a for a in sys.argv[1:] if not a.startswith('--')]; opt = set(sys.argv[1:]) - set(args)
rd = lambda n: list(csv.DictReader(open(f'{ME}/{n}', encoding='utf-8'), delimiter='\t', quoting=3))
blob = lambda b: hashlib.sha1(b'blob %d\0' % len(b) + b).hexdigest()
def main():
    if not os.path.isdir('rebuild/src/compiled') or not args: sys.exit(__doc__)
    P = {os.path.basename(f)[:-5]: f for f in glob.glob(ME + '/patches/*/*.diff')}; G = {}
    for a, f in P.items(): G.setdefault(os.path.basename(os.path.dirname(f)), []).append(a)
    if args == ['list']: [print(g, len(l)) for g, l in sorted(G.items())]; return 0
    first = {r['row']: r['names_first'].split() for r in rd('PROVEN.tsv')}; nm = {r['retail_address']: r for r in rd('EDITS.tsv') if r['method'] == 'auto_respell'}; rows = []; bad = 0
    ap = lambda f: subprocess.run(['git', 'apply'] + (['--check'] if '--check' in opt else []) + [f], capture_output=True, text=True)
    for a in args:
        if a == 'G00_HEADERS':
            r = ap(ME + '/patches/G00_headers.diff'); print('G00_HEADERS', 'ok' if not r.returncode else r.stderr.strip().splitlines()[-1]); bad += bool(r.returncode)
        elif a in G: rows += sorted(G[a])
        elif a.lower() in P: rows.append(a.lower())
        else: print('no such group or row:', a); bad += 1
    n = 0
    for o in rows:
        t = open(P[o], 'rb').read().decode('latin-1'); p = re.search(r'^--- a/(.*)$', t, re.M).group(1).strip(); pre = re.search(r'^index ([0-9a-f]+)\.\.', t, re.M).group(1); why = ''
        if not os.path.exists(p): why = 'no file ' + p
        elif re.search(r'^\+#include "engine/(fable_slot_types|\w+Slots)\.h"', t, re.M) and not os.path.exists('rebuild/include/engine/fable_slot_types.h') and '--check' not in opt: why = 'apply G00_HEADERS first'
        elif '--names-later' not in opt:
            old = [x for x in first.get(o, []) if x in nm and os.path.exists(nm[x]['file_or_row']) and nm[x]['old'].split('@')[0] in open(nm[x]['file_or_row'], encoding='utf-8', errors='replace').read() and nm[x]['new'] not in open(nm[x]['file_or_row'], encoding='utf-8', errors='replace').read()]
            if old: why = 'names first: ' + ' '.join(old)
        moved = os.path.exists(p) and not blob(open(p, 'rb').read()).startswith(pre)
        if not why:
            r = ap(P[o]); why = r.stderr.strip().splitlines()[-1] if r.returncode else ''
        if why: print(o, 'left alone:', why); bad += 1
        else:
            n += 1
            if moved: print(o, 'applied to a file that changed since the proof: build and step6.sh judge it anew')
    print(n, 'rows', 'would apply' if '--check' in opt else 'applied', '-', bad, 'left alone'); return bool(bad)
if __name__ == '__main__': sys.exit(main())
