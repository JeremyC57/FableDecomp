#!/usr/bin/env python3
"""test_eqobj.py : kit/eqobj.py (gate step 4b, includers passed by their object) must refuse what it should. Real landed rows, compiled here (lane env: S, FABLE_ROOT, wine).
Comparison: 0x00605570 (jump tables with $L labels) and 0x005465C0 (class tables), 0x00A446A0 (exception data), their objects changed one place at a time. Gate mode: a scratch copy of the include tree with one
changed line in the header the row reads. Last line: ALL PASS / FAILED."""
import os, re, shutil, struct, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__)); KIT = os.path.dirname(HERE); sys.path.insert(0, KIT); import eqobj as E
R = os.environ['FABLE_ROOT']; os.chdir(R); CC = os.path.join(KIT, '..', '..', 'c32x', 'fx', 'cc.py'); ok = True
sys.path.insert(0, 'tools/decomp_pipeline'); import naming_status as NS; ENT = NS.landed_rows(); T = tempfile.mkdtemp(dir=os.environ.get('S') or None)
N = 0; WANT = 28   # a case that is lost must not read as a pass
def t(what, cond):
    global ok, N; N += 1; ok &= bool(cond); print(('PASS ' if cond else 'FAIL ') + what)
def comp(a, o):
    kv = ENT[a]; subprocess.run([sys.executable, '-I', CC, 'rebuild/src/compiled/' + kv['Source'], o] + [f for f in kv.get('CompilerFlags', '').split() if f not in ('/O2', '/Oy', '/W3')], check=True, capture_output=True)
def walk(d):
    """(offset of the record, name, section, storage class, aux) of every symbol"""
    ps, ns = struct.unpack_from('<II', d, 8); st = ps + 18 * ns; i = 0
    while i < ns:
        o = ps + 18 * i; b = d[o:o + 8]
        if b[:4] == b'\0\0\0\0': q = st + struct.unpack_from('<I', b, 4)[0]; n = d[q:d.index(b'\0', q)].decode('latin1')
        else: n = b.rstrip(b'\0').decode('latin1')
        yield o, n, struct.unpack_from('<h', d, o + 12)[0], d[o + 16], d[o + 17]; i += 1 + d[o + 17]
def sect(d, i): return struct.unpack_from('<IIIIIIHHI', d, 20 + 40 * (i - 1) + 8)   # vsize va rawsize rawptr relptr lnptr nrel nln chars
def cmpd(x, y):
    p = [os.path.join(T, n) for n in ('x.obj', 'y.obj')]; [open(q, 'wb').write(z) for q, z in zip(p, (x, y))]; return E.compare(*p)
def named(d, n, new):   # the symbol record at offset n gets a short name of its own
    e = bytearray(d); e[n:n + 8] = new.encode().ljust(8, b'\0'); return bytes(e)
o1, o2 = os.path.join(T, 'a.obj'), os.path.join(T, 'b.obj'); comp('00605570', o1); comp('005465c0', o2); A, B = open(o1, 'rb').read(), open(o2, 'rb').read()
SA = list(walk(A)); SB = list(walk(B)); idx = lambda d, o: (o - struct.unpack_from('<I', d, 8)[0]) // 18
t('untouched objects are the same', not cmpd(A, A) and not cmpd(B, B))
e = bytearray(A); struct.pack_into('<I', e, 4, 12345); t('another time stamp only: same', not cmpd(A, bytes(e)))
code = next(s for _, n, s, c, x in SA if c == 2 and s > 0 and sect(A, s)[8] & 0x20 and sect(A, s)[6] > 3); z = sect(A, code)
rel = {struct.unpack_from('<I', A, z[4] + 10 * k)[0] + j for k in range(z[6]) for j in range(4)}; at = next(i for i in range(z[2]) if i not in rel)
e = bytearray(A); e[z[3] + at] ^= 1; t('one code byte changed: refused', cmpd(A, bytes(e)))
off = min(rel); e = bytearray(A); e[z[3] + off] ^= 1; t('one addend changed: refused', cmpd(A, bytes(e)))
und = [idx(A, o) for o, n, s, c, x in SA if s == 0 and c == 2]; k = next(k for k in range(z[6]) if struct.unpack_from('<I', A, z[4] + 10 * k + 4)[0] in und)
was = struct.unpack_from('<I', A, z[4] + 10 * k + 4)[0]; e = bytearray(A); struct.pack_into('<I', e, z[4] + 10 * k + 4, next(u for u in und if u != was)); t('a relocation to another name: refused', cmpd(A, bytes(e)))
e = bytearray(A); struct.pack_into('<H', e, z[4] + 10 * k + 8, 6 if struct.unpack_from('<H', A, z[4] + 10 * k + 8)[0] != 6 else 20); t('a relocation of another type: refused', cmpd(A, bytes(e)))
vt = next(s for _, n, s, c, x in SB if s > 0 and n.startswith('??_7') and len({struct.unpack_from('<I', B, sect(B, s)[4] + 10 * k + 4)[0] for k in range(sect(B, s)[6])}) > 1); v = sect(B, vt); r = [struct.unpack_from('<I', B, v[4] + 10 * k + 4)[0] for k in range(v[6])]; j = next(j for j in range(1, len(r)) if r[j] != r[j - 1])
e = bytearray(B); struct.pack_into('<I', e, v[4] + 10 * j + 4, r[j - 1]); t('one class table slot changed: refused', cmpd(B, bytes(e)))
# a symbol more: the string table moves back by one record, no index changes
ps, ns = struct.unpack_from('<II', A, 8); en = ps + 18 * ns; e = bytearray(A[:en] + b'_extra\0\0' + struct.pack('<IhHBB', 0, 0, 0, 2, 0) + A[en:]); struct.pack_into('<I', e, 12, ns + 1); t('a symbol more: refused', cmpd(A, bytes(e)) and cmpd(bytes(e), A))
c = next((o, s) for o, n, s, c, x in SB if c == 3 and x and s > 0 and B[o + 18 + 14] == 2); e = bytearray(B); e[c[0] + 18 + 14] = 1; t('a COMDAT selection changed: refused', cmpd(B, bytes(e)))
o3 = os.path.join(T, 'c.obj'); comp('00a446a0', o3); D = open(o3, 'rb').read(); SD = list(walk(D)); a5, k5 = next((o, s) for o, n, s, c, x in SD if n == '.xdata$x' and c == 3 and x and D[o + 18 + 14] == 5)
e = bytearray(D); w = struct.unpack_from('<H', D, a5 + 18 + 12)[0]; struct.pack_into('<H', e, a5 + 18 + 12, next(s for o, n, s, c, x in SD if c == 3 and x and s > 0 and s not in (w, k5) and not n.startswith('.debug')))
t('the same EH object is the same', not cmpd(D, D)); t('exception data associated with another function: refused', cmpd(D, bytes(e)))
e = bytearray(A); struct.pack_into('<I', e, 20 + 40 * (code - 1) + 36, z[8] ^ 0x02000000); t('other section characteristics: refused', cmpd(A, bytes(e)))
lb = [(o, n, s) for o, n, s, c, x in SA if E.LAB.fullmatch(n) and c == 3 and s > 0 and len(n) < 8]; d = A
for i, (o, n, s) in enumerate(lb): d = named(d, o, '$L%d' % (int(n[2:]) + 7))
t('%d labels renumbered: same' % len(lb), len(lb) > 2 and not cmpd(A, d))
t('two labels of the object under one name: refused', cmpd(A, named(A, lb[1][0], lb[0][1])))
vals = {}; [vals.setdefault((s, struct.unpack_from('<I', A, o + 8)[0]), []).append(o) for o, n, s in lb]; one = [v[0] for v in vals.values() if len(v) == 1][:2]; e = bytearray(A); e[one[0] + 8:one[0] + 12], e[one[1] + 8:one[1] + 12] = A[one[1] + 8:one[1] + 12], A[one[0] + 8:one[0] + 12]
t('two labels change places, the relocations do not follow: refused', cmpd(A, bytes(e)))
o = next(o for o, n, s, c, x in SA if c == 2 and s > 0); t('a function under another name: refused', cmpd(A, named(A, o, '_other')))
t('a label where the other object has a function: refused', cmpd(A, named(A, o, '$L1')))
# gate mode
HD = 'engine/CAIStateGroupBase.h'; a = '008ff247'; x = '008ff270' if '008ff270' in ENT else next(k for k in ENT if k != a)
def tree(edit):
    n = os.path.join(T, 'new%d' % len(os.listdir(T)), 'rebuild', 'include'); os.makedirs(os.path.dirname(n)); shutil.copytree('rebuild/include', n); os.symlink(os.path.abspath('rebuild/src'), n[:-7] + 'src')
    p = os.path.join(n, HD); s = open(p).read(); q = edit(s); assert q != s; open(p, 'w').write(q); return n
OLD = os.path.join(T, 'old', 'rebuild', 'include'); os.makedirs(os.path.dirname(OLD)); shutil.copytree('rebuild/include', OLD)
def g(new, equiv, kit=(), rows=(a,), env=None):
    o = tempfile.mkdtemp(dir=T); w = lambda n, s: open(os.path.join(o, n), 'w').write(s); w('eq.txt', '\n'.join(rows) + '\n'); w('E.tsv', ''.join(l + '\n' for l in equiv)); w('kit.txt', '\n'.join(kit) + '\n')
    q = subprocess.run([sys.executable, '-I', os.path.join(KIT, 'eqobj.py'), 'gate', o + '/eq.txt', o + '/E.tsv', o + '/kit.txt', OLD, new, o], capture_output=True, text=True, env={**os.environ, **(env or {})}); L = q.stdout.splitlines(); print('    ' + (L or [q.stderr[-200:]])[-1]); return q.returncode, q.stdout + q.stderr, o
src = a + '\tsrc\tDIFF\t\tx'; same = tree(lambda s: s.replace('class CAIStateGroupBase', 'class CEqobjUnused;\nclass CAIStateGroupBase', 1)); r = g(same, [src])
t('an unused declaration in the header: passed by the object, listed', r[0] == 0 and 'equal objects 1' in r[1] and open(r[2] + '/EQOBJ_rows.txt').read().split() == [a])
# the new virtual stands in a place the row sees: behind OnActivate it would be under a macro this row does not set, and the object would rightly be the same
vb = tree(lambda s: s.replace('    CAIStateGroupBase();      ', '    virtual void EqobjExtra(); CAIStateGroupBase();      ', 1)); r = g(vb, [src]); t('a virtual function more, the includer outside the kit: refused', r[0] == 1 and 'REFUSED ' + a in r[1])
r = g(vb, [src], kit=(a,)); t('the same includer as a kit row: not compiled here', r[0] == 0 and 'kit rows 1' in r[1])
er = tree(lambda s: s + '\n#ifndef EQOBJ_X\n#define EQOBJ_X\nclass { broken\n#endif\n'); r = g(er, [src]); t('an includer that does not compile: refused', r[0] == 1 and 'no object with the kit headers' in r[1])
r = g(same, [src], env={'C32X_CC_TIMEOUT': '0'}); t('a timeout: refused', r[0] == 1)
r = g(same, [src, a + '\ttest\tDIFF\t\tx']); t('its test reads the header: refused', r[0] == 1 and 'its test' in r[1])
r = g(same, [a + '\tsrc\tDIFF\tcpp-error-new\tx']); t('a preprocessor error only under the new header: refused', r[0] == 1)
r = g(same, [x + '\t?\tERROR\tOSError\tx'], rows=(a, x)); t('a line that is no plain difference: refused', r[0] == 1)
r = g(same, [src], rows=(x,)); t('a differing row that the gate did not list: refused', r[0] == 1)
t('a row that compiles a file the kit changes: refused', E.verdict([a], [src.split('\t')], set(), {a}, {a: []})[0].get(a, '').startswith('compiles a file'))
t('a row that was never compared: refused', a in E.verdict([a], [src.split('\t')], set(), set(), {})[0])
shutil.rmtree(T); ok &= N == WANT; print('%d of %d cases' % (N, WANT), 'ALL PASS' if ok else 'FAILED'); sys.exit(not ok)
