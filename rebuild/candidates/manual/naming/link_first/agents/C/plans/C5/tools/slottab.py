#!/usr/bin/env python3
"""slottab.py: for every engine table of TABLES.tsv, slot by slot: retail's function (Fable.exe), the landed row's name, the PDB name.
Writes tmp/SLOTTAB.tsv (table, retail table, slot, retail fn, landed names, pdb name, pdb sets, access/const text, relation).
relation: same | row_differs (the landed name is not the PDB name) | no_pdb | no_row | dtor | pure
--fault: shifts one slot of the first table (a deliberate mistake); the count of row_differs must rise."""
import collections, csv, glob, os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pdbvirt
S, W = os.environ['S'], os.environ['FABLE_ROOT']; T = S + '/research/C5/tmp'
E = open(os.environ['FABLE_EXE'], 'rb').read(); u32 = lambda va: struct.unpack_from('<I', E, va - 0x400000)[0]
L = W + '/rebuild/candidates/manual/naming/link_first/agents/C/lists/'
TAB = [r for r in csv.DictReader(open(L + 'TABLES.tsv'), delimiter='\t') if r['part'] == 'engine']
selfs = collections.defaultdict(list)
for l in open(W + '/rebuild/oracles/self_symbols.tsv'):
    q = l.rstrip('\n').split('\t')
    if q[1] and q[0] != 'address': selfs[q[0]].append(q[1])
LK = {r['retail_address']: r['name_of_the_retail_row'] for r in csv.DictReader(open(L + 'SLOTS.tsv'), delimiter='\t') if r['name_of_the_retail_row'].startswith(('?', '_', '@'))}
def leaf(a):
    for f in glob.glob(f'{W}/rebuild/src/compiled/{a[:2]}/{a[2:4]}/*_{a}.cpp'):
        m = re.search(r'^//\s*Leaf:\s*(\S+)', open(f, errors='replace').read(), re.M)
        if m and re.search(r'Z$|@\d+$|^_|^@', m[1]): break
    else: m = None
    cen = glob.glob(f'{S}/census/cache/{a}.*')          # the lane's census: the symbol the compiled object really has
    if cen:
        h = open(cen[0]).readline().rstrip('\n').split('\t')
        if h[0] == '#' and h[-1].strip(): return [h[-1]]
    lk = LK.get(a)                                       # the name account A's link has for the row (SLOTS.tsv)
    if lk: return [lk]
    if m and re.search(r'Z$|@\d+$|^_|^@', m[1]): return [m[1]]
    return selfs.get(a) or ([m[1]] if m else [])
def pdbclass(t):
    """(class for the PDB, base of a second table)"""
    m = re.match(r'\?\?_7((?:[A-Za-z_]\w*@)+)@6B(.*)@$', t); c = m[1].split('@')[:-1]; base = m[2]
    c = [x for x in c if not re.match('FableCons_|N_00', x)]
    c[0] = re.sub('_Retail$|NativeView$|ConstructorView$|Native$', '', c[0])
    b = base.split('@')[0] if base else None
    return '::'.join(reversed(c)), b
def base_table(v, c, b):
    """slots of the table of c's base b (a direct or indirect base, not the first): the base's table with the overriders on the way"""
    r = v.rec(c)
    if not r: return None
    for x, o in r[0]:
        if x.split('::')[-1] == b: t = v.table(x)
        else: t = base_table(v, x, b)
        if t:
            t = list(t)
            for nm, acc, p, vo, const, ty, cg in r[1]:
                key = '~' if nm.startswith('~') else nm
                for k, y in enumerate(t):
                    if y and y[0] == key and (key == '~' or (y[3] == const and v.args(y[4]) == v.args(ty))): t[k] = (key, c, acc, const, ty, p in (5, 6))
            return t
    return None
def spell(c): return '@'.join(reversed(c.split('::')))
def main():
    P = pdbvirt.load(); out = []; fault = '--fault' in sys.argv; first = True
    for r in TAB:
        t = r['table']; c, b = pdbclass(t); va = int(r['retail_address'], 16); n = int(r['retail_slots'])
        for k in range(n):
            fn = '%08x' % u32(va + 4 * (k if not (fault and first) else (k + 1) % n)); land = leaf(fn); got = {}
            info = ''
            for nm, v in P.items():
                tt = base_table(v, c, b) if b else v.table(c)
                if not tt or k >= len(tt) or not tt[k]: continue
                x = tt[k]; cand = v.bym.get((x[1], x[0]), set())
                if len(cand) > 1: cand = {q for q in cand if re.search(r'@@[A-Z]%s[A-Z]' % ('B' if x[3] else 'A'), q)} or cand
                e = v.exe_table(c, t if b else None)
                if e and k < len(e):
                    hit = {q for q in e[k][1] if q in cand}; cand = hit or cand
                info = '%s|%s::%s|%s|%s' % (x[2], x[1], x[0], 'const' if x[3] else '', 'pure' if x[5] else '')
                got[nm] = (x, cand)
            fw = got.get('FableWin') or got.get('Ego_r'); x = fw and fw[0]
            names = set().union(*[g[1] for g in got.values()]) if got else set()
            if not got: rel = 'no_pdb'
            elif x[0] == '~': rel = 'dtor' if any(re.match(r'\?\?_[GE]' + re.escape(spell(x[1])) + '@@', q) for q in land) else 'dtor_differs'
            elif not land: rel = 'no_row'
            elif x[5]: rel = 'pure'
            elif not names: rel = 'same_method' if any(q.startswith('?%s@%s@@' % (x[0], spell(x[1]))) for q in land) else 'no_name'
            elif names & set(land): rel = 'same'
            elif any(q.startswith('?%s@%s@@' % (x[0], spell(x[1]))) for q in land): rel = 'signature_differs'
            else: rel = 'row_differs'
            ln = sorted(len(v.table(c) or []) for v in P.values()) if not b else []
            out.append((t, '%08x' % va, str(k), fn, ' '.join(land), ' '.join(sorted(names)), ' '.join(got), info, rel, '/'.join(map(str, ln))))
        first = False
    open(T + ('/SLOTTAB_fault.tsv' if fault else '/SLOTTAB.tsv'), 'w').write('table\tretail\tslot\tfn\tlanded\tpdb\tsets\tinfo\trelation\tpdb_len\n' + ''.join('\t'.join(x) + '\n' for x in out))
    print(len(out), 'slots', collections.Counter(x[8] for x in out))
if __name__ == '__main__': main()
