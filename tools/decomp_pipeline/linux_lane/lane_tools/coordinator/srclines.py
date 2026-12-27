#!/usr/bin/env python3
"""srclines.py PDB EXE OBJ_FUNCTIONS.tsv WHAT... : the source file and the lines each function was written on, from the debug PDB's line tables

WHAT is an object with a range of its function numbers (tc_inventory_quests.obj:42-56; without a range the whole object) or a text to look for in the
decorated or plain name ('?Get@CFoo@@', 'CFoo::Get'). OBJ_FUNCTIONS.tsv is ghidra_out/fablewin_obj_functions.tsv or egor_obj_functions.tsv, EXE the program
of that PDB (FableWin.exe, ego_r.exe).

What it shows about the form of a function: a line in a HEADER is an inline function (it could not stand there otherwise). A line in the class's own .cpp says only
where the text stands: a function written there may still be `inline`. In FableWin.pdb (built without optimising) ordinary functions stand in the order of their
lines; one that stands in the object BEHIND a function with a higher line was emitted on demand, so it was inline. Folded functions of Ego_r.exe carry
the lines of the one body that stayed: use FableWin for them. An implicit function has no line of its own or the line of its class."""
import struct, sys
class Pdb:
    def __init__(s, p):
        s.f = open(p, 'rb'); h = s.f.read(60); assert h[:24] == b'Microsoft C/C++ MSF 7.00', 'no PDB 7.00'
        s.bs, _, _, dl, _, bm = struct.unpack_from('<6I', h, 32); k = (dl + s.bs - 1) // s.bs
        s.f.seek(bm * s.bs); d = b''.join(s.page(x) for x in struct.unpack('<%dI' % k, s.f.read(4 * k)))[:dl]
        c = struct.unpack_from('<I', d)[0]; o = 4 + 4 * c; s.dir = []
        for q in struct.unpack_from('<%dI' % c, d, 4):
            q = 0 if q == 0xffffffff else q; b = (q + s.bs - 1) // s.bs; s.dir.append((q, struct.unpack_from('<%dI' % b, d, o))); o += 4 * b
        s.names = next(x for x in (s.stream(i) for i in range(5, c) if s.dir[i][0] > 12 and s.page(s.dir[i][1][0])[:4] == b'\xfe\xef\xfe\xef'))
    def page(s, x): s.f.seek(x * s.bs); return s.f.read(s.bs)
    def stream(s, i): q, b = s.dir[i]; return b''.join(s.page(x) for x in b)[:q]
    def modules(s):
        """{object name: (stream, bytes of symbols, of C11 lines, of C13 lines)}"""
        d = s.stream(3); o = 64; e = o + struct.unpack_from('<I', d, 24)[0]; out = {}
        while o < e:
            sn, sy, c11, c13 = (struct.unpack_from('<H', d, o + 34)[0],) + struct.unpack_from('<3I', d, o + 36)
            a = o + 64; z = d.index(b'\0', a); y = d.index(b'\0', z + 1); out.setdefault(d[a:z].decode('latin1').lower(), (sn, sy, c11, c13)); o = (y + 4) & ~3
        return out
    def lines(s, m):
        """[(segment, offset, size, file, [(offset, line)])] of one module"""
        sn, sy, c11, c13 = m
        if sn == 0xffff or not c13: return []
        b = s.stream(sn)[sy + c11:sy + c11 + c13]; i, chk, raw, out = 0, b'', [], []
        while i + 8 <= len(b):
            t, n = struct.unpack_from('<2I', b, i); x = b[i + 8:i + 8 + n]; i += 8 + ((n + 3) & ~3)
            if t == 0xf4: chk = x
            elif t == 0xf2:
                off, seg, _, cb = struct.unpack_from('<I2HI', x); j = 12
                while j < len(x):
                    f, k, z = struct.unpack_from('<3I', x, j); raw.append((seg, off, cb, f, [(o, l & 0xffffff) for o, l in (struct.unpack_from('<2I', x, j + 12 + 8 * q) for q in range(k))])); j += z
        for seg, off, cb, f, L in raw:
            a = 12 + struct.unpack_from('<I', chk, f)[0]; out.append((seg, off, cb, s.names[a:s.names.index(b'\0', a)].decode('latin1'), L))
        return out
def segments(p):
    d = open(p, 'rb').read(4096); e = struct.unpack_from('<I', d, 60)[0]; n, = struct.unpack_from('<H', d, e + 6); o = e + 24 + struct.unpack_from('<H', d, e + 20)[0]; base, = struct.unpack_from('<I', d, e + 52)
    return [base + struct.unpack_from('<I', d, o + 40 * i + 12)[0] for i in range(n)]
def main(a):
    pdb, seg = Pdb(a[0]), segments(a[1]); F = [l.rstrip('\r\n').split('\t') for l in open(a[2], encoding='latin1')]; F = [q for q in F if len(q) > 6 and q[1].isdigit()]; mods = pdb.modules(); cache = {}
    for w in a[3:]:
        ob, _, rg = w.partition(':') if '.obj' in w.lower() else ('', '', '')
        if ob: lo, _, hi = rg.partition('-'); lo, hi = int(lo or 0), int(hi or lo or 10 ** 9); L = [q for q in F if q[0].lower().endswith('\\' + ob.lower()) and lo <= int(q[1]) <= hi]
        else: L = [q for q in F if w in q[5] or w in q[6]]
        if not L: print('nothing found for', w)
        for q in L:
            m = q[0].lower()
            if m not in cache:
                cache[m] = {}
                for s, off, cb, fn, ln in pdb.lines(mods[m]) if m in mods else []: cache[m].setdefault(seg[s - 1] + off, []).append((fn, ln))
            va = int(q[2], 16); hit = cache[m].get(va, [])
            print(q[0].split('\\')[-1], q[1], q[2], q[5][:110], '|', '; '.join('%s %d-%d' % (fn.replace('/', '\\').split('\\')[-1], min(l for _, l in ln), max(l for _, l in ln)) for fn, ln in hit if ln) or 'no lines')
if __name__ == '__main__':
    if len(sys.argv) < 5: sys.exit(__doc__)
    main(sys.argv[1:])
