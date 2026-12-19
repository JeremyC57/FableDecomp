#!/usr/bin/env python3
"""slotname.py ADDR... : for a retail Fable.exe function referenced from vtables, name its slot from the same class's vtable
in ego_r.exe (egor_pdb_names) and FableWin.exe (fablewin_pdb_names), matched by RTTI type name + COL offset."""
import sys, os, struct, functools
S = '/tmp/claude-0/s/998039617953/scratchpad'; G = S + '/wt_lf4/ghidra_out'
EX = {'retail': os.environ.get('FABLE_EXE', S + '/dl/game/Fable The Lost Chapters/Fable.exe'),
      'egor': S + '/dl/debug_owner/ego_r.exe', 'fwin': S + '/dl/debug_owner/FableWin.exe'}
NM = {'egor': G + '/egor_pdb_names.tsv', 'fwin': G + '/fablewin_pdb_names.tsv'}

class PE:
    def __init__(s, p):
        d = s.d = open(p, 'rb').read(); pe = struct.unpack_from('<I', d, 0x3c)[0]
        ns = struct.unpack_from('<H', d, pe + 6)[0]; oh = struct.unpack_from('<H', d, pe + 20)[0]
        s.base = struct.unpack_from('<I', d, pe + 24 + 28)[0]; s.secs = []
        for i in range(ns):
            o = pe + 24 + oh + 40 * i; vs, va, rs, ro = struct.unpack_from('<IIII', d, o + 8)
            ch = struct.unpack_from('<I', d, o + 36)[0]; s.secs.append((s.base + va, max(vs, rs), ro, rs, ch))
    def off(s, a):
        for va, vs, ro, rs, ch in s.secs:
            if va <= a < va + rs: return ro + a - va
    def u32(s, a):
        o = s.off(a); return None if o is None else struct.unpack_from('<I', s.d, o)[0]
    def isx(s, a):
        for va, vs, ro, rs, ch in s.secs:
            if va <= a < va + vs: return bool(ch & 0x20000000)
        return False
    @functools.cached_property
    def vtables(s):
        """list of (vtable_va, type_name, col_offset) via COLs: [sig=0][offset][cdOffset][pTD][pCHD]"""
        d = s.d; out = []; tds = {}
        for va, vs, ro, rs, ch in s.secs:
            if ch & 0x20000000: continue
            i = d.find(b'.?A', ro, ro + rs)
            while i != -1:
                e = d.find(b'\0', i); tds[va + (i - ro) - 8] = d[i:e].decode('latin1'); i = d.find(b'.?A', e, ro + rs)
        cols = {}
        for va, vs, ro, rs, ch in s.secs:
            if ch & 0x20000000: continue
            for o in range(ro, ro + rs - 20, 4):
                sig, off, cd, td = struct.unpack_from('<IIII', d, o)
                if sig == 0 and td in tds and off < 0x10000: cols[va + o - ro] = (tds[td], off)
        for va, vs, ro, rs, ch in s.secs:
            if ch & 0x20000000: continue
            for o in range(ro, ro + rs - 8, 4):
                c = struct.unpack_from('<I', d, o)[0]
                if c in cols and s.isx(struct.unpack_from('<I', d, o + 4)[0]):
                    out.append((va + o - ro + 4,) + cols[c])
        return out
    def slots(s, vt, cap=1200):
        r = []
        for i in range(cap):
            p = s.u32(vt + 4 * i)
            if p is None or not s.isx(p): break
            if i and any(v == vt + 4 * i for v, _, _ in s.vtables): break
            r.append(p)
        return r
    def follow(s, a):
        o = s.off(a)
        for _ in range(3):
            if o is not None and s.d[o] == 0xE9: a = (a + 5 + struct.unpack_from('<i', s.d, o + 1)[0]) & 0xffffffff; o = s.off(a)
            else: break
        return a

def names(k):
    m = {}
    for l in open(NM[k], encoding='utf-8', errors='replace'):
        p = l.rstrip('\n').split('\t')
        if len(p) >= 2: m.setdefault(int(p[0], 16), p[1])
    return m

def main(addrs):
    R = PE(EX['retail']); D = {k: PE(EX[k]) for k in ('egor', 'fwin')}; N = {k: names(k) for k in D}
    idx = {k: {} for k in D}
    for k in D:
        for vt, tn, off in D[k].vtables: idx[k].setdefault((tn, off), vt)
    man = {}
    for l in open(S + '/wt_lf4/rebuild/manifest/functions.tsv'):
        q = l.split('\t')
        if len(q) > 2 and q[0] != 'address' and not q[1].startswith('sub_'): man[int(q[0], 16)] = q[1].split('::')[-1]
    def short(n):
        import re
        m = re.match(r'\?(\w+)@', n); return m.group(1) if m else n
    hits = {}
    for vt, tn, off in R.vtables:
        for i, p in enumerate(R.slots(vt)):
            hits.setdefault(p, []).append((vt, tn, off, i))
    for a in addrs:
        A = int(a, 16)
        for vt, tn, off, i in hits.get(A, []):
            res = []
            for k in D:
                v = idx[k].get((tn, off))
                if v is None: res.append(f'{k}:novt'); continue
                sl = D[k].slots(v)
                if i >= len(sl): res.append(f'{k}:short({len(sl)})'); continue
                t = D[k].follow(sl[i]); nm = N[k].get(t, "?%08x" % t)
                rs = R.slots(vt); agree = 0; tot = 0
                for j in (i - 2, i - 1, i + 1, i + 2):
                    if 0 <= j < len(rs) and j < len(sl) and rs[j] in man:
                        tot += 1; agree += man[rs[j]] == short(N[k].get(D[k].follow(sl[j]), ''))
                res.append(f'{k}:{nm} [n{agree}/{tot} len{len(sl)}v{len(rs)}]')
            print(f'{A:08x}\t{tn}\t+{off:x}\tvt {vt:08x}\tslot {i}\t' + '\t'.join(res))
        if A not in hits: print(f'{A:08x}\tnot-in-rtti-vtable')

if __name__ == '__main__': main(sys.argv[1:])
