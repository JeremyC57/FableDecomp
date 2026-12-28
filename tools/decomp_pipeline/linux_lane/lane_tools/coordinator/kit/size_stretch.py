#!/usr/bin/env python3
"""size_stretch.py: may the section alignment of a function go from 16 to 1 although its address in Fable.exe is a multiple of 16? (leafeq.py R1d, gate step 7d)
cl 13.10.3077 writes alignment 16 for a function compiled for speed and 1 for one compiled for size, and nothing else; the linker puts int3 / nop bytes before a
function of alignment 16 that would not start on 16. So a function of alignment 1 stands on a multiple of 16 by chance once in 16. All of these must hold
(account C's check of 2026-12-26, agents/C/state/align_check_2026-12-26/REPORT.md; found right for 2,501 functions whose alignment Fable.exe proves, wrong for none):
  A. no filler byte (0xCC, 0x90) stands directly before the function;
  B. on each side of it NEED function starts that are no multiple of 16 (each proves alignment 1) come before the first filler byte;
  C. the row is listed in rebuild/oracles/size_stretch.tsv with its symbol, and the section of that symbol has alignment 1 in FableWin.pdb or Ego_r.pdb and another value in
     neither. The coordinator adds a row with `table`; a name in neither PDB is refused there.
D. (the gate) the row's step-4 grade equals HEAD's.
B may be replaced, for a row whose line in the list has a fifth column `BEFORE,AFTER` (owner, 2026-12-28, for 0x00415E50 alone, at the edge of its source file): one side has NEED starts, the other at
least one, and the row's neighbours in the manifest are those two, both no multiple of 16. The coordinator writes the column by hand, only where both belong to the row's own object; `table` does not
print it, so a line made anew needs it again.
  size_stretch.py check EXE FUNCTIONS.tsv TABLE ADDR SYMBOL      prints the measurement; exit 0 when A, B and C hold
  size_stretch.py table FableWin.pdb Ego_r.pdb NAMES.tsv ADDR...   prints the TABLE lines (NAMES.tsv: address, symbol; naming/status/NAMES.tsv), read from the section contributions of the PDBs
The other way, 1 to 16 (leafeq.py R1e; owner, 2026-12-28: "Allow with proof"). link.exe 7.10.3077 puts filler only before a function of alignment 16 (test link of 2026-12-28: 60 functions of alignment 1
with none, 64 of alignment 16). All of these must hold, measured in Fable.exe:
  a. the function starts on a multiple of 16;
  b. from the end of the function before it (its address and length in auto-re-candidates.tsv at HEAD) to the start stand 1 to 15 bytes, all 0xCC. This is the proof. A function before it without a row, or
     from a library, proves nothing: an object that is not cut into functions fills its own gaps;
  c. from its own end (the size of the section in the object) to the next multiple of 16 stands at least one byte, all 0xCC: a condition of the owner, no proof (it shows the alignment of the next function);
  d. the row is listed in rebuild/oracles/pad_align.tsv with its symbol and exactly the places measured; the coordinator adds lines with `padtable`. e. (the gate) the step-4 grade equals HEAD's.
  size_stretch.py pad EXE LENGTHS.tsv ADDR SIZE                    prints the measurement; exit 0 when a, b and c hold
  size_stretch.py padtable EXE LENGTHS.tsv NAMES.tsv LIBRARY.tsv[,VENDOR.tsv] ADDR...   prints the lines of pad_align.tsv; a refused address goes to stderr"""
import bisect, struct, sys
NEED = 10; FILL = (0xCC, 0x90)
class Stretch:
    def __init__(self, exe, starts):
        d = self.d = open(exe, 'rb').read(); pe = struct.unpack_from('<I', d, 60)[0]; n = struct.unpack_from('<H', d, pe + 6)[0]; o = pe + 24 + struct.unpack_from('<H', d, pe + 20)[0]
        base = struct.unpack_from('<I', d, pe + 52)[0]
        for i in range(n):
            if d[o + 40 * i:o + 40 * i + 8].rstrip(b'\0') == b'.text': vs, va, _, rp = struct.unpack_from('<IIII', d, o + 40 * i + 8); self.lo, self.hi, self.off = base + va, base + va + vs, rp - base - va
        self.f = sorted({a for a in starts if self.lo <= a < self.hi})
    def byte(self, a): return self.d[self.off + a]
    def side(self, a, step):   # (starts passed that are no multiple of 16, the last address reached): stops at NEED, at a filler byte before a start, at a padded function the list lacks
        i = bisect.bisect_left(self.f, a); p = a; n = 0
        while n < NEED and 0 <= i + step < len(self.f):
            i += step; q = self.f[i]; lo, hi = min(p, q), max(p, q)
            if self.byte(q - 1) in FILL or any(self.byte(m - 1) == 0xCC != self.byte(m) for m in range((lo | 15) + 1, hi, 16)): break
            n += q % 16 != 0; p = q
        return n, p
    def measure(self, a, near=None):   # (A and B hold, text)
        i = bisect.bisect_left(self.f, a)
        if i == len(self.f) or self.f[i] != a: return False, '0x%08X is no function start of the manifest' % a
        if self.byte(a - 1) in FILL: return False, 'a filler byte 0x%02X stands before 0x%08X: alignment 16 is proven' % (self.byte(a - 1), a)
        (dn, lo), (up, hi) = self.side(a, -1), self.side(a, 1)
        nb = self.f[max(i - 1, 0)], self.f[min(i + 1, len(self.f) - 1)]
        if near and near == nb and min(dn, up) >= 1 and max(dn, up) >= NEED and all(q % 16 for q in nb):
            return True, 'no filler byte before it; at the edge of its source file: the functions beside it, 0x%08X and 0x%08X, have alignment 1; %d and %d such starts before any filler' % (nb + (dn, up))
        return dn >= NEED and up >= NEED, 'no filler byte before it; %d starts of alignment 1 down to 0x%08X and %d up to 0x%08X before any filler (%d on each side needed)' % (dn, lo, up, hi, NEED)
def starts(path): return [int(l[:8], 16) for l in open(path, encoding='utf-8', errors='replace') if l[8:9] == '\t' and l[0] == '0']
def pdb_ok(f, e): return '1' in (f, e) and {f, e} <= {'1', '-'}
def listed(path, a, sym):   # (C holds, text)
    for l in open(path, encoding='utf-8', errors='replace'):
        q = l.rstrip('\r\n').split('\t')
        if len(q) > 3 and q[0] != 'address' and int(q[0], 16) == a:
            if q[1] != sym: return False, 'size_stretch.tsv lists 0x%08X as %s, not as %s' % (a, q[1], sym)
            return pdb_ok(q[2], q[3]), 'section alignment in FableWin.pdb %s, in Ego_r.pdb %s' % (q[2], q[3])
    return False, '0x%08X is not listed in size_stretch.tsv' % a
def near(path, a):   # the fifth column of the row's line: (function before, function behind) or None
    for l in open(path, encoding='utf-8', errors='replace'):
        q = l.rstrip('\r\n').split('\t')
        if len(q) > 4 and q[0] != 'address' and int(q[0], 16) == a: return tuple(int(x, 16) for x in q[4].split(','))
def verdict(exe, functions, table, a, sym):
    (k1, t1), (k2, t2) = Stretch(exe, starts(functions)).measure(a, near(table, a)), listed(table, a, sym); return k1 and k2, t1 + '; ' + t2
def at_head(a, sym):   # for leafeq.py: HEAD's manifest and list, never those of the kit under test
    import os, subprocess, tempfile
    show = lambda p: subprocess.run(['git', 'show', 'HEAD:' + p], capture_output=True)
    with tempfile.TemporaryDirectory() as d:
        for n, p in (('t', 'rebuild/oracles/size_stretch.tsv'), ('f', 'rebuild/manifest/functions.tsv')):
            r = show(p)
            if r.returncode: return False, 'no %s at HEAD' % p
            open(os.path.join(d, n), 'wb').write(r.stdout)
        k, t = listed(os.path.join(d, 't'), a, sym)
        if not k: return False, t
        exe = os.environ.get('FABLE_EXE')
        return verdict(exe, os.path.join(d, 'f'), os.path.join(d, 't'), a, sym) if exe else (False, 'FABLE_EXE is not set')
def lengths(path):   # {address: length}
    r = {}
    for l in open(path, encoding='utf-8', errors='replace'):
        q = l.split('\t', 3)
        if len(q) > 2 and q[0][:1] == '0' and q[2].isdigit(): r[int(q[0], 16)] = int(q[2])
    return r
def pad(exe, ln, a, size):   # (a, b and c hold, text, (previous, its end, the function's end, the next multiple of 16))
    X = Stretch(exe, ()); say = '0x%08X ' % a; ks = sorted(ln); i = bisect.bisect_left(ks, a)
    if a % 16 or not X.lo < a < X.hi: return False, say + 'does not start on a multiple of 16 in .text', None
    if not i: return False, say + 'has no function before it', None
    pv = ks[i - 1]; pe = pv + ln[pv]; e = a + size; n = (e + 15) & ~15; at = (pv, pe, e, n)
    if pe >= a: return False, say + 'follows 0x%08X, which ends at 0x%08X: no filler before it' % (pv, pe), at
    if a - pe > 15 or any(X.byte(m) != 0xCC for m in range(pe, a)): return False, say + 'is not 1 to 15 bytes 0xCC behind the end 0x%08X of 0x%08X' % (pe, pv), at
    if n == e or any(X.byte(m) != 0xCC for m in range(e, n)): return False, say + 'ends at 0x%08X without 0xCC up to the next multiple of 16' % e, at
    return True, '%d bytes 0xCC from the end 0x%08X of 0x%08X to 0x%08X, %d behind it from 0x%08X to 0x%08X' % (a - pe, pe, pv, a, n - e, e, n), at
PAD_HEAD = 'address\tsymbol\tprevious\tprevious_end\tend\tnext_16'
def pad_line(a, sym, at): return '\t'.join(['%08x' % a, sym] + ['%08x' % x for x in at])
def pad_at_head(a, sym, size):   # for leafeq.py: HEAD's lengths and list, never those of the kit under test
    import os, subprocess, tempfile
    exe = os.environ.get('FABLE_EXE')
    if not exe: return False, 'FABLE_EXE is not set'
    with tempfile.TemporaryDirectory() as d:
        for n in ('pad_align.tsv', 'auto-re-candidates.tsv'):
            r = subprocess.run(['git', 'show', 'HEAD:rebuild/oracles/' + n], capture_output=True)
            if r.returncode: return False, 'no rebuild/oracles/%s at HEAD' % n
            open(os.path.join(d, n), 'wb').write(r.stdout)
            if n == 'pad_align.tsv':
                l = [x for x in r.stdout.decode('utf-8', 'replace').splitlines() if x[:9] == '%08x\t' % a]
                if len(l) != 1: return False, '0x%08X stands %d times in pad_align.tsv' % (a, len(l))
        k, t, at = pad(exe, lengths(os.path.join(d, 'auto-re-candidates.tsv')), a, size)
    if k and l[0] != pad_line(a, sym, at): return False, 'pad_align.tsv has another symbol or other places for 0x%08X: %s' % (a, l[0])
    return k, t
def pdb_align(path, names):   # {name: '1', '16', ... or 'mixed'}: the alignment of the section contribution that begins at the symbol
    h = open(path, 'rb'); b = h.read(0x400); assert b.startswith(b'Microsoft C/C++ MSF 7.00'), path; ps, _, _, dsz = struct.unpack_from('<4I', b, 32)
    def pg(n): h.seek(n * ps); return h.read(ps)
    nb = (dsz + ps - 1) // ps; nm = (4 * nb + ps - 1) // ps; h.seek(52)
    mp = struct.unpack('<%dI' % nm, h.read(4 * nm)); m = struct.unpack('<%dI' % nb, b''.join(pg(x) for x in mp)[:4 * nb])
    d = b''.join(pg(x) for x in m)[:dsz]; ns = struct.unpack_from('<I', d)[0]; sz = struct.unpack_from('<%dI' % ns, d, 4); o = 4 + 4 * ns; st = []
    for s in sz: n = 0 if s == 0xffffffff else (s + ps - 1) // ps; st.append(struct.unpack_from('<%dI' % n, d, o)); o += 4 * n
    rd = lambda k: b''.join(pg(x) for x in st[k])[:sz[k]]
    D = rd(3); rec = struct.unpack_from('<H', D, 20)[0]; mi, sc = struct.unpack_from('<ii', D, 24); q = 64 + mi; w = 28 if struct.unpack_from('<I', D, q)[0] == 0xeffe0000 + 19970605 else 32
    con = {}
    for i in range((sc - 4) // w):
        s, _, of, _, ch = struct.unpack_from('<HHiiI', D, q + 4 + w * i); con[s, of] = 1 << ((ch >> 20 & 15) - 1) if ch >> 20 & 15 else 16
    R = rd(rec); p = 0; res = {}
    while p + 4 <= len(R):
        l, k = struct.unpack_from('<HH', R, p)
        if k in (0x110e, 0x1009):
            of, s = struct.unpack_from('<IH', R, p + 8); n = (R[p + 14:R.index(b'\0', p + 14)] if k == 0x110e else R[p + 15:p + 15 + R[p + 14]]).decode('latin1')
            if (names is None or n in names) and (s, of) in con: v = str(con[s, of]); res[n] = v if res.get(n, v) == v else 'mixed'
        p += l + 2
    return res
if __name__ == '__main__':
    if sys.argv[1:2] == ['check'] and len(sys.argv) == 7:
        k, t = verdict(*sys.argv[2:5], int(sys.argv[5], 16), sys.argv[6]); print('size stretch', 'YES' if k else 'NO', t); sys.exit(0 if k else 1)
    if sys.argv[1:2] == ['pad'] and len(sys.argv) == 6:
        k, t, _ = pad(sys.argv[2], lengths(sys.argv[3]), int(sys.argv[4], 16), int(sys.argv[5])); print('pad', 'YES' if k else 'NO', t); sys.exit(0 if k else 1)
    if sys.argv[1:2] == ['padtable'] and len(sys.argv) > 6:
        ln = lengths(sys.argv[3]); lib = {int(l[:8], 16) for p in sys.argv[5].split(',') for l in open(p, encoding='utf-8', errors='replace') if l[:1] == '0' and l[8:9] == '\t'}; bad = 0; print(PAD_HEAD)
        nm = {q[0].lower(): q[1] for q in (l.rstrip('\r\n').split('\t') for l in open(sys.argv[4], encoding='utf-8', errors='replace')) if len(q) > 1}
        for a in sorted({int(x, 16) for x in sys.argv[6:]}):
            s = nm.get('%08x' % a); k, t, at = pad(sys.argv[2], ln, a, ln[a]) if a in ln else (False, '0x%08X has no length' % a, None)
            if k and at[0] in lib: k, t = False, '0x%08X follows 0x%08X, a library function' % (a, at[0])
            if k and not s: k, t = False, '0x%08X has no name' % a
            if k: print(pad_line(a, s, at))
            else: bad += 1; print(t, file=sys.stderr)
        sys.exit(1 if bad else 0)
    if sys.argv[1:2] == ['table'] and len(sys.argv) > 5:
        want = {a.lower() for a in sys.argv[5:]}; nm = {}
        for l in open(sys.argv[4], encoding='utf-8', errors='replace'):
            q = l.rstrip('\r\n').split('\t')
            if q[0].lower() in want: nm[q[0].lower()] = q[1]
        f, e = pdb_align(sys.argv[2], set(nm.values())), pdb_align(sys.argv[3], set(nm.values())); bad = 0; print('address\tsymbol\tfablewin_pdb\tego_r_pdb')
        for a in sorted(want):
            v = (f.get(nm.get(a), '-'), e.get(nm.get(a), '-')); ok = pdb_ok(*v); bad += not ok; print('\t'.join((a, nm.get(a, '?')) + v), file=sys.stdout if ok else sys.stderr)
        sys.exit(1 if bad else 0)
    sys.exit(__doc__)
