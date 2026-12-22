#!/usr/bin/env python3
"""slot_name_check.py KIT_DIR [...] | --landed : stop a generated name where the retail class table gives the real one.

A generated link-only name (descriptive basis `generated:link-only...`) is allowed only with no name evidence anywhere. This check reads the
RTTI vftables straight from the retail exe ($FABLE_EXE), so it does not depend on a lane's own evidence tables (GEN_B05, 2026-12-21: 18 rows of
anonymous-namespace CCreatureAction_* classes were taken as evidence-free although FableWin.pdb names all 18).
A row fails (SLOT_NAME) when its address sits in a class's primary RTTI vftable at slot k, some PDB name set lists a method of that class, and the
method name is the one PDB-named landed rows hold at slot k of tables that share a function pointer with this one at the same index.
It also fails (SLOT_REVIEW) when a PDB lists methods of the class but no landed row settles slot k: read the class's PDB virtual-method list first.
SLOT_NORTTI: the same for class tables without RTTI (the script band; NR6, 2026-12-22: 29 landed generated names were GetParentScript, Init and other
PDB methods of NScript classes). The class is the one PDB-named landed rows hold in slots of the same table; the free PDB methods are printed.
A reviewed exception is a line `address<TAB>reason` in the kit's SLOT_REVIEW_OK.tsv (never for a row whose real name is known).
Run from the repo root. Exit 1 when a row fails, 2 when the check cannot run. PDB names are printed only, never written."""
import sys, os, re, csv, struct, collections, array
sys.path.insert(0, 'tools/decomp_pipeline')
import naming_status as N

def tables(path):
    d = open(path, 'rb').read(); pe = struct.unpack_from('<I', d, 0x3c)[0]
    n, = struct.unpack_from('<H', d, pe+6); oh, = struct.unpack_from('<H', d, pe+20); sec = []
    for i in range(n):
        o = pe+24+oh+40*i; vs, va, rs, rp = struct.unpack_from('<IIII', d, o+8)
        sec.append((d[o:o+8].rstrip(b'\0').decode('latin1'), 0x400000+va, rp, rs))
    def off(a):
        for _, v, rp, rs in sec:
            if v <= a < v+rs: return rp+a-v
    def u(a):
        o = off(a); return struct.unpack_from('<I', d, o)[0] if o is not None and o+4 <= len(d) else 0
    tx = [s for s in sec if s[0] == '.text'][0]; code = lambda a: tx[1] <= a < tx[1]+tx[3]
    vt = {}
    for nm, v, rp, rs in sec:
        if nm == '.text': continue
        for o in range(0, rs-8, 4):
            col = u(v+o)
            if not off(col) or not code(u(v+o+4)) or u(col): continue
            td = off(u(col+12))
            if not td: continue
            s = d[td+8:d.find(b'\0', td+8, td+400)]
            if s[:3] == b'.?A': vt[v+o+4] = (s.decode('latin1')[4:], u(col+4))
    fn = {}
    for a in vt:
        l = []
        while code(u(a+4*len(l))) and (not l or a+4*len(l) not in vt): l.append(u(a+4*len(l)))
        fn[a] = l
    return vt, fn

def plain_tables(path, vt):
    """class tables without RTTI: a run of code pointers that starts at an address the code uses as an immediate and ends at the next such address"""
    d = open(path, 'rb').read(); pe = struct.unpack_from('<I', d, 0x3c)[0]
    n, = struct.unpack_from('<H', d, pe+6); oh, = struct.unpack_from('<H', d, pe+20); sec = []
    for i in range(n):
        o = pe+24+oh+40*i; vs, va, rs, rp = struct.unpack_from('<IIII', d, o+8); sec.append((d[o:o+8].rstrip(b'\0').decode('latin1'), 0x400000+va, rp, rs))
    tx = [s for s in sec if s[0] == '.text'][0]; T = d[tx[2]:tx[2]+tx[3]]; ptr = {}
    for nm, v, rp, rs in sec:
        if nm != '.text':
            w = array.array('I', d[rp:rp+rs//4*4]); ptr.update((v+4*i, x) for i, x in enumerate(w) if tx[1] <= x < tx[1]+tx[3])
    start = set()
    for k in range(4): start.update(x for x in array.array('I', T[k:k+(len(T)-k)//4*4]) if x in ptr)
    out = {}
    for a in start:
        if a in vt: continue
        l = [ptr[a]]
        while a+4*len(l) in ptr and a+4*len(l) not in start and a+4*len(l) not in vt: l.append(ptr[a+4*len(l)])
        if len(l) > 1: out[a] = l
    return out

def main():
    exe = os.environ.get('FABLE_EXE')
    if len(sys.argv) < 2 or not exe or not os.path.exists(exe): print('SLOT_CHECK cannot run: need a kit dir and $FABLE_EXE'); return 2
    rows = {}
    for k in sys.argv[1:]:
        for r in csv.reader(open('rebuild/oracles/descriptive_names.tsv' if k == '--landed' else k+'/DESCRIPTIVE.tsv', encoding='utf-8'), delimiter='\t', quoting=csv.QUOTE_NONE):
            if any(c.startswith('generated:link-only') for c in r) and r[0] != 'remove':
                a = next(c for c in r if re.fullmatch(r'(?:0x)?[0-9A-Fa-f]{8}', c)).lower()[-8:]; rows[a] = next(c for c in r if a in c.lower() and c.lower()[-8:] != a or c[:1] in '?_@')
    ps = N.pdb_sets(); vt, fn = tables(exe); self_ = {}
    if len(vt) < 2000 or len(ps) < 100000: print('SLOT_CHECK cannot run: %d vftables, %d PDB names' % (len(vt), len(ps))); return 2
    for l in open('rebuild/oracles/self_symbols.tsv', encoding='utf-8'):
        p = l.rstrip('\n').split('\t'); self_[p[0]] = p[1]
    at = collections.defaultdict(list); share = collections.defaultdict(set); meth = collections.defaultdict(set)
    for a, l in fn.items():
        for k, f in enumerate(l): at[f].append((a, k)); share[k, f].add(a)
    for x in ps:
        m = re.match(r'\?(\w+)@(\w+)@', x)
        if m: meth[m[2]].add(x)
    bad = seen = 0; ok = set()
    for k in sys.argv[1:]:
        if os.path.exists(k+'/SLOT_REVIEW_OK.tsv'): ok |= {l.split('\t')[0].strip().lower() for l in open(k+'/SLOT_REVIEW_OK.tsv', encoding='utf-8') if len(l.rstrip('\n').split('\t')) > 1 and l.rstrip('\n').split('\t')[1].strip()}
    leaf = dict(self_)   # selves that self_symbols.tsv does not list: the row source's Leaf line
    for root, _, fs in os.walk('rebuild/src/compiled'):
        for f in fs:
            m = re.search(r'_(0[01][0-9a-f]{6})\.cpp$', f)
            if m and m[1] not in leaf:
                x = re.search(r'^// Leaf: (\S+)', open(root+'/'+f, encoding='utf-8', errors='replace').read(4000), re.M)
                if x: leaf[m[1]] = x[1]
    pt = plain_tables(exe, vt); uses = collections.Counter(f for l in list(pt.values())+list(fn.values()) for f in l); qual = collections.defaultdict(set)
    path = lambda s: (lambda m: m and m[1])(re.match(r'(?:\?\?_[GE]|\?[A-Za-z]\w*@)((?:\w+@)+)@[A-Z]', s))
    for x in ps:
        if path(x): qual[path(x)].add(x)
    for v, l in sorted(pt.items()):
        for k, f in enumerate(l):
            a = '%08x' % f
            if a not in rows or a in ok: continue
            seen += 1; cl = collections.Counter(path(s) for j, g in enumerate(l) if j != k and uses[g] == 1 for s in [leaf.get('%08x' % g, '')] if s in ps and path(s))
            if not cl or uses[f] > 1: continue
            c = cl.most_common(1)[0][0]; have = {leaf.get('%08x' % g) for g in l}; free = sorted(x for x in qual[c] if x[:2] != '??' and x not in have and re.search(r'@@[EMU][AB]E', x))
            if free: bad += 1; print('SLOT_NORTTI %s %s: slot %d of table %08x (%s); free virtual PDB methods: %s' % (a, rows[a][:60], k, v, c.rstrip('@'), ' '.join(free[:6])))
    for a in sorted(rows):
        for v, k in at.get(int(a, 16), ()):
            seen += 1; cls = vt[v][0].split('@')[0]
            if vt[v][1]: continue
            kin = {t for j, f in enumerate(fn[v]) for t in share[j, f]} - {v}
            vote = collections.Counter(s.split('@')[0][1:] for t in kin if k < len(fn[t]) for s in [self_.get('%08x' % fn[t][k], '')] if s in ps and s[:2] != '??')
            hit = [x for x in meth[cls] if x.split('@')[0][1:] in vote]
            if not hit and any(x[:2] != '??' for x in meth[cls]):
                bad += 1; print('SLOT_REVIEW %s %s: slot %d of %s; a PDB lists %d methods of the class' % (a, rows[a][:60], k, cls, len(meth[cls])))
            if hit: bad += 1; print('SLOT_NAME %s %s: slot %d of %s is %s' % (a, rows[a][:60], k, cls, ' or '.join(sorted(hit))))
    print('SLOT_CHECK %s: %d generated rows, %d in class-table slots, %d with a real or possible name' % ('STOP' if bad else 'OK', len(rows), seen, bad))
    return 1 if bad else 0

if __name__ == '__main__': sys.exit(main())
