#!/usr/bin/env python3
"""grade.py: tables of a compiled object against retail. tables(obj bytes) -> {??_7 name: [slot symbol]}; check(name, syms) -> (verdict, [slot lines]).
A slot is ROW when the symbol is the name of the landed row at retail's address, PDB when it is the PDB name of that slot while the row still has a
stand-in name (rename first), DTOR for the class's own ??_G / ??_E at a destructor slot, PURE for __purecall at a pure slot, else BAD. A table is right when
its length is retail's and no slot is BAD. Command: grade.py OBJ [...]; --fault swaps two slots of every table before checking (must give BAD)."""
import collections, csv, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.environ['FABLE_ROOT'] + '/tools/decomp_pipeline/linux_lane/lane_tools/link_first/gen')
import lkcommon as L
T = os.environ['S'] + '/research/C5/tmp'
TAB = collections.defaultdict(list)
for x in csv.DictReader(open(T + '/SLOTTAB.tsv'), delimiter='\t'): TAB[x['table']].append(x)
def tables(b):
    o = L.Obj(b); out = {}
    for nm, sec, val, scl, _ in list(o.syms.values()):
        if sec > 0 and scl == 2 and nm.startswith('??_7'):
            rel = {r[0]: r for r in o.relocs(sec)}; n = (len(o.data(sec)) - val) // 4
            out[nm] = [o.syms[rel[val + 4 * k][1]][0] if val + 4 * k in rel else None for k in range(n)]
    return out
def cls(sym): m = re.match(r'\?\?_[GE](.*?@@)', sym or ''); return m and m[1]
def check(nm, sy, alias=None):
    t = TAB.get(alias or nm)
    if not t: return None, []
    own = re.match(r'\?\?_7(.*?@@)', nm)[1]; ln = []; c = collections.Counter()
    for k in range(max(len(sy), len(t))):
        s = sy[k] if k < len(sy) else None; x = t[k] if k < len(t) else None
        if not x: v = 'BAD extra'
        elif s is None: v = 'BAD missing'
        elif s in x['landed'].split(): v = 'ROW'
        elif x['relation'].startswith('dtor') and cls(s): v = 'DTOR' if cls(s) == own else 'BAD other class dtor'
        elif s in x['pdb'].split(): v = 'PDB'
        elif x['relation'] == 'no_pdb' and cls(s) == own: v = 'DTOR'
        else: v = 'BAD'
        c[v.split()[0]] += 1
        if v != 'ROW': ln.append('  slot %d %s: %s | retail %s %s | pdb %s' % (k, v, s, x and x['fn'], x and x['landed'], x and x['pdb']))
    return ('right' if not c['BAD'] else 'WRONG') + ' %d slots ' % len(sy) + ' '.join('%s=%d' % q for q in sorted(c.items())), ln
if __name__ == '__main__':
    a = [x for x in sys.argv[1:] if not x.startswith('-')]; tot = collections.Counter()
    for f in a:
        for nm, sy in sorted(tables(open(f, 'rb').read()).items()):
            if '--fault' in sys.argv and len(sy) > 2: sy[1], sy[2] = sy[2], sy[1]
            v, ln = check(nm, sy)
            if v: tot[v.split()[0]] += 1; print(nm, v); ('-q' in sys.argv or print('\n'.join(l for l in ln if ' BAD' in l or '-v' in sys.argv)))
    print('TOTAL', dict(tot))
