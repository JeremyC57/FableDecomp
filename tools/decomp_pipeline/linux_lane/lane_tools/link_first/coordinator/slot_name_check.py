#!/usr/bin/env python3
"""slot_name_check.py KIT_DIR [...] | --landed : stop a generated name where the retail class table gives the real one.

A generated link-only name (descriptive basis `generated:link-only...`) is allowed only with no name evidence anywhere. This check reads the
RTTI vftables straight from the retail exe ($FABLE_EXE), so it does not depend on a lane's own evidence tables (GEN_B05, 2026-12-21: 18 rows of
anonymous-namespace CCreatureAction_* classes were taken as evidence-free although FableWin.pdb names all 18).
A row fails (SLOT_NAME) when its address sits in a class's primary RTTI vftable at slot k, some PDB name set lists a method of that class, and the
method name is the one PDB-named landed rows hold at slot k of tables that share a function pointer with this one at the same index.
It also fails (SLOT_REVIEW) when a PDB lists methods of the class but no landed row settles slot k: read the class's PDB virtual-method list first.
Run from the repo root. Exit 1 when a row fails, 2 when the check cannot run. PDB names are printed only, never written."""
import sys, os, re, csv, struct, collections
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
    bad = seen = 0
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
    print('SLOT_CHECK %s: %d generated rows, %d in RTTI vftable slots, %d with a real or possible name' % ('STOP' if bad else 'OK', len(rows), seen, bad))
    return 1 if bad else 0

if __name__ == '__main__': sys.exit(main())
