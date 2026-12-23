#!/usr/bin/env python3
"""Virtual tables of the classes of a PDB build, two readings that must agree:
(1) type records: per class its bases and virtual methods (access, slot of a new virtual) -> slot -> last overrider;
(2) the exe that goes with the PDB: the words of its `??_7X@@6B@` public -> names of the publics there.
Class V(pdb path, exe path, public names tsv). v.slots(cls) -> list of (method name, overrider class, access, kind, {mangled}).
Reads only; writes a pickle cache in the folder of $C5TMP."""
import collections, os, pickle, re, struct, sys
sys.path.insert(0, os.environ['FABLE_ROOT'] + '/tools/decomp_pipeline/linux_lane/lane_tools/link_first/gen')
import pdbdata
ACC = {0: '?', 1: 'private', 2: 'protected', 3: 'public'}

class V:
    def __init__(s, pdb, exe, names):
        P = pdbdata.Pdb(pdb); s.t = P.t; s.P = P; s.full = P.full
        s.pub = {}; s.at = collections.defaultdict(set)
        for l in open(names, errors='replace'):
            q = l.rstrip('\n').split('\t')
            if len(q) > 1 and re.match('^[0-9a-f]{8}$', q[0]):
                s.pub[q[1]] = int(q[0], 16); s.at[int(q[0], 16)].add(q[1])
        s.bym = collections.defaultdict(set)
        for n in s.pub:
            m = re.match(r'\?([A-Za-z_]\w*)@((?:[A-Za-z_]\w*@)+)@', n)
            if m: s.bym['::'.join(reversed(m[2].split('@')[:-1])), m[1]].add(n)
            m = re.match(r'\?\?1((?:[A-Za-z_]\w*@)+)@', n)
            if m: s.bym['::'.join(reversed(m[1].split('@')[:-1])), '~'].add(n)
        b = s.b = open(exe, 'rb').read(); pe, = struct.unpack_from('<I', b, 60)
        n, = struct.unpack_from('<H', b, pe + 6); o = pe + 24 + struct.unpack_from('<H', b, pe + 20)[0]; s.base, = struct.unpack_from('<I', b, pe + 52)
        s.secs = [(b[o+40*i:o+40*i+8].rstrip(b'\0'),) + struct.unpack_from('<IIII', b, o + 40 * i + 8) for i in range(n)]
        for nm7, at in P.vars.items():                 # tables: public data symbols `??_7X@@6B@` (the tsv has functions only)
            if nm7.startswith('??_7') and len(at) == 1:
                sg, of = next(iter(at)); va = s.base + s.secs[sg - 1][2] + of; s.pub[nm7] = va; s.at[va].add(nm7)
        delattr(s, 'P')
    def u32(s, va):
        for nm, vs, v, rs, rp in s.secs:
            if s.base + v <= va < s.base + v + rs: return struct.unpack_from('<I', s.b, rp + va - s.base - v)[0]
    def text(s, va): return any(nm.startswith(b'.text') and s.base + v <= va < s.base + v + max(vs, rs) for nm, vs, v, rs, rp in s.secs)
    def thunk(s, va):
        for nm, vs, v, rs, rp in s.secs:
            if s.base + v <= va < s.base + v + rs:
                q = rp + va - s.base - v
                if s.b[q] == 0xE9: return va + 5 + struct.unpack_from('<i', s.b, q + 1)[0]
        return va
    def cls(s, i):
        k, b = s.t[i]; return pdbdata.Pdb._class(s, i)[1]
    def _num(s, b, q): return pdbdata.Pdb._num(b, q)
    def rec(s, c):
        """(bases [(name, offset)], methods [(name, access, prop, slot offset or None, const, argcount)])"""
        i = s.full.get(c)
        if i is None: return None
        bases, ms = [], []; j = struct.unpack_from('<I', s.t[i][1], 4)[0]
        def one(nm, a, ty, vo):
            p = a >> 2 & 7
            if p in (1, 4, 5, 6):
                const = False; k, r = s.t[ty]
                this = struct.unpack_from('<I', r, 8)[0] if k == 0x1009 else 0
                if this >= 0x1000:
                    e = struct.unpack_from('<I', s.t[this][1], 0)[0]
                    if e >= 0x1000 and s.t[e][0] == 0x1001: const = bool(struct.unpack_from('<H', s.t[e][1], 4)[0] & 1)
                ms.append((nm, ACC[a & 3], p, vo, const, ty, bool(a & 0x100)))
        while j:
            b = s.t[j][1]; o = 0; j = 0
            while o < len(b):
                if b[o] >= 0xF0: o += b[o] & 15; continue
                k = struct.unpack_from('<H', b, o)[0]
                if k == 0x1400: v, q = s._num(b, o + 8); bases.append((s.cls(struct.unpack_from('<I', b, o + 4)[0]), v)); o = q
                elif k == 0x150D: o = b.index(b'\0', s._num(b, o + 8)[1]) + 1
                elif k in (0x1401, 0x1402): bases.append(('virtual base', None)); o = s._num(b, s._num(b, o + 12)[1])[1]
                elif k == 0x1409: o += 8
                elif k == 0x1404: j = struct.unpack_from('<I', b, o + 4)[0]; o = len(b)
                elif k == 0x150F:
                    m = struct.unpack_from('<I', b, o + 4)[0]; e = b.index(b'\0', o + 8); nm = b[o+8:e].decode('latin1'); o = e + 1
                    r = s.t[m][1]; q = 0
                    while q < len(r):
                        a, _, ty = struct.unpack_from('<HHI', r, q); q += 8; vo = None
                        if a >> 2 & 7 in (4, 6): vo, = struct.unpack_from('<I', r, q); q += 4
                        one(nm, a, ty, vo)
                elif k in (0x150E, 0x1510): o = b.index(b'\0', o + 8) + 1
                elif k == 0x1511:
                    a, ty = struct.unpack_from('<HI', b, o + 2); q = o + 8; vo = None
                    if a >> 2 & 7 in (4, 6): vo, = struct.unpack_from('<I', b, q); q += 4
                    e = b.index(b'\0', q); one(b[q:e].decode('latin1'), a, ty, vo); o = e + 1
                elif k == 0x1502: o = b.index(b'\0', s._num(b, o + 4)[1]) + 1
                else: raise ValueError(hex(k))
        return bases, ms
    def args(s, ty):
        k, r = s.t[ty]; al, = struct.unpack_from('<I', r, 16)
        n, = struct.unpack_from('<I', s.t[al][1], 0); return tuple(s.tn(x) for x in struct.unpack_from('<%dI' % n, s.t[al][1], 4))
    def ret(s, ty): return s.tn(struct.unpack_from('<I', s.t[ty][1], 0)[0])
    def tn(s, i):
        B = {3: 'void', 0x10: 'signed char', 0x20: 'unsigned char', 0x70: 'char', 0x71: 'wchar_t', 0x11: 'short', 0x21: 'unsigned short', 0x72: 'short', 0x73: 'unsigned short', 0x12: 'long',
             0x22: 'unsigned long', 0x74: 'int', 0x75: 'unsigned int', 0x40: 'float', 0x41: 'double', 0x30: 'bool', 0x13: '__int64', 0x76: '__int64', 0x23: 'unsigned __int64', 0x77: 'unsigned __int64', 0: '...'}
        if i < 0x1000: return B.get(i & 0xff, 't%x' % i) + ('*' if i & 0x700 else '')
        k, r = s.t[i]
        if k == 0x1001:
            m, a = struct.unpack_from('<IH', r, 0); x = s.tn(m)
            return (x + ' const' if x.endswith('*') else 'const ' + x) if a & 1 else x
        if k == 0x1002:
            m, a = struct.unpack_from('<II', r, 0)
            if m >= 0x1000 and s.t[m][0] == 0x1008:
                f = s.t[m][1]; al = s.t[struct.unpack_from('<I', f, 8)[0]][1]; n, = struct.unpack_from('<I', al, 0)
                return '%s (*)(%s)' % (s.tn(struct.unpack_from('<I', f, 0)[0]), ', '.join(s.tn(x) for x in struct.unpack_from('<%dI' % n, al, 4)))
            return s.tn(m) + ('&' if a >> 5 & 7 == 1 else '*')
        if k in (0x1504, 0x1505, 0x1506): return s.cls(i)
        if k == 0x1507: return r[12:].split(b'\0')[0].decode('latin1')
        if k == 0x1503: return s.tn(struct.unpack_from('<I', r, 0)[0]) + '[]'
        return 'x%x' % k
    def table(s, c, seen=()):
        """slots of the table at offset 0 by the type records: [(method, last overrider, access, const, type)]"""
        r = s.rec(c)
        if r is None: return None
        bases, ms = r; t = []
        prim = [b for b, o in bases if o == 0]
        for b in prim:
            t = s.table(b) or []
            if t: break
        t = list(t)
        for nm, acc, p, vo, const, ty, cg in ms:
            key = '~' if nm.startswith('~') else nm
            if nm.startswith('__vecDel') or nm.startswith('__local'): continue
            if vo is not None:
                k = vo // 4
                while len(t) <= k: t.append(None)
                t[k] = (key, c, acc, const, ty, p in (5, 6))
            else:
                for k, x in enumerate(t):
                    if x and x[0] == key and (key == '~' or (x[3] == const and s.args(x[4]) == s.args(ty))): t[k] = (key, c, acc, const, ty, p in (5, 6))
        return t
    def exe_table(s, c, sym=None):
        sym = sym or '??_7%s@@6B@' % '@'.join(reversed(c.split('::')))
        a = s.pub.get(sym)
        if a is None: return None
        out = []
        while True:
            w = s.u32(a + 4 * len(out))
            if w is None or not s.text(w): break
            if out and any(n.startswith('??_7') for n in s.at.get(a + 4 * len(out), ())): break
            out.append((w, s.at.get(w) or s.at.get(s.thunk(w)) or set()))
        return out
    def slots(s, c):
        t = s.table(c); e = s.exe_table(c); out = []
        for k in range(max(len(t or ()), len(e or ()))):
            x = t[k] if t and k < len(t) else None; names = e[k][1] if e and k < len(e) else set()
            cand = s.bym.get((x[1], x[0]), set()) if x else set()
            if x and len(cand) > 1:
                c2 = {n for n in cand if re.search(r'@@[A-Z]%s[A-Z]' % ('B' if x[3] else 'A'), n)}; cand = c2 or cand
            hit = {n for n in names if n in cand}
            out.append((x, hit or cand, bool(hit), names))
        return out

def load():
    S = os.environ['S']; W = os.environ['FABLE_ROOT']; T = os.environ.get('C5TMP', S + '/research/C5/tmp'); out = {}
    for nm, pdb, exe, tsv in (('Ego_r', 'Ego_r.pdb', 'ego_r.exe', 'egor_pdb_names.tsv'), ('FableWin', 'FableWin.pdb', 'FableWin.exe', 'fablewin_pdb_names.tsv')):
        f = f'{T}/{nm}.pickle'
        if os.path.exists(f): out[nm] = pickle.load(open(f, 'rb')); continue
        v = V(f'{S}/pdb/debug tlc/{pdb}', f'{S}/pdb/debug tlc/{exe}', f'{W}/ghidra_out/{tsv}'); pickle.dump(v, open(f, 'wb')); out[nm] = v
    return out
if __name__ == '__main__':
    import pdbvirt; load = pdbvirt.load
    P = load()
    for c in sys.argv[1:]:
        for nm, v in P.items():
            print('==', nm, c, 'bases', (v.rec(c) or [None])[0], 'exe slots', len(v.exe_table(c) or []))
            for k, (x, n, ok, all_) in enumerate(v.slots(c)):
                print(k, (x[2], x[1] + '::' + x[0], 'PURE' if x[5] else '') if x else None, 'exe' if ok else 'type only', sorted(n)[:3], '' if ok else sorted(all_)[:2])
