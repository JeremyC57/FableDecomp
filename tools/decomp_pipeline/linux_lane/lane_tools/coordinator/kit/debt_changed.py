#!/usr/bin/env python3
"""debt_changed.py KIT_DIR ADDRESS NEW.obj HEAD.obj OUT_DIR < symbols : (N1_TOOLS3; kit/land_check.sh step 5) an owner's NEQ / NEQ_AMBIG copy
that its HEAD object also has (same retail address and symbol, under the kit's TABLE_CHANGES `replace` map) is HEAD's debt only when it
is the same copy: comdat_cmp.py IDENTICAL (selection, size, bytes, relocation names) to HEAD's own copy under the kit's respells, with
`?A0x` hashes normalised. Reads the new-spelling symbols on stdin, prints each one whose copy changed, and writes OUT_DIR/DEBTCMP_<address>_<n>.txt.
The relocation map applied to HEAD's copy: TABLE_CHANGES `replace old -> new`, RENAME.tsv (lines for this address or for all),
RENAMED.tsv (old_symbol -> the kit's SELF_SYMBOLS spelling of its target) and the regenerated `$L` label map (kit/lmap.py).
(EXTRA_RULES: a kit does not change the shape of a copy that is already DIFFERENT unless the change makes it IDENTICAL; a copy made
IDENTICAL to its home reads EQ in pk_all and never reaches this check.)"""
import csv, os, subprocess, sys
nr, a, new, head, out = sys.argv[1:6]; kt = os.path.dirname(os.path.abspath(__file__))
def tsv(n):
    p = os.path.join(nr, n)
    return list(csv.DictReader(open(p), delimiter='\t', quoting=csv.QUOTE_NONE)) if os.path.exists(p) else []
rmap = {r['symbol'].split(' -> ')[0]: r['symbol'].split(' -> ')[1] for r in tsv('TABLE_CHANGES.tsv') if r.get('action') == 'replace' and ' -> ' in (r.get('symbol') or '')}
m = dict(rmap)
for r in tsv('RENAME.tsv'):
    if r.get('old') and r.get('new') and (not r.get('address') or r['address'].lower() == a.lower()) and not r['old'].startswith('$L'): m[r['old']] = r['new']
sp = os.path.join(nr, 'SELF_SYMBOLS.tsv')   # no header: address symbol ...
self_ = {q[0].lower(): q[1] for q in (l.split('\t') for l in (open(sp).read().splitlines() if os.path.exists(sp) else [])) if len(q) > 1 and q[0] != 'address'}
for r in tsv('RENAMED.tsv'):
    t = (r.get('target') or '').lower()
    if r.get('old_symbol') and t in self_: m[r['old_symbol']] = self_[t]
lm = subprocess.run([sys.executable, os.path.join(kt, 'lmap.py'), head, new], capture_output=True, text=True).stdout
for l in lm.splitlines():
    q = l.split('\t')
    if len(q) >= 2: m[q[0]] = q[1]
mp = os.path.join(out, f'DEBTMAP_{a}.tsv'); open(mp, 'w').write('old\tnew\n' + ''.join(f'{k}\t{v}\n' for k, v in m.items()))
inv = {v: k for k, v in rmap.items()}
import anon_hash; ah = anon_hash.pair(new, head)   # (account C, 2026-12-27) a name on stdin has the new object's ?A0x hash; HEAD's object defines the copy under its own
def head_name(s): return inv.get(s, s).replace('?A0x' + ah[0], '?A0x' + ah[1]) if ah else inv.get(s, s)
for i, s in enumerate(l.strip() for l in sys.stdin):
    if not s: continue
    r = subprocess.run([sys.executable, os.path.join(kt, 'comdat_cmp.py'), s, new, head, f'--sym-b={head_name(s)}', f'--map={mp}', '--norm-anon'],
                       capture_output=True, text=True)
    open(os.path.join(out, f'DEBTCMP_{a}_{i}.txt'), 'w').write(f'# {s} (HEAD {head_name(s)})\n' + r.stdout + r.stderr)
    if r.returncode != 0: print(s)
