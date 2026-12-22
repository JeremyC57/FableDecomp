#!/usr/bin/env python3
"""objeq_rename_negtest.py OBJ... : checks objeq_rename.py on real objects with two or more $T (EH) tables or `.text` functions. Per object: the untouched copy must
PASS; a copy in which two symbols of equally named sections change places everywhere (the symbol records are exchanged, so every use follows) must FAIL. The inputs are
only read. Last line: NEGTEST PASS / FAIL."""
import sys, os, struct, subprocess, tempfile
T = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'objeq_rename.py')
def names(d):
    ps, ns = struct.unpack_from('<II', d, 8); st = ps + 18 * ns; i = 0
    while i < ns:
        o = ps + 18 * i; b = d[o:o + 8]
        if b[:4] == b'\0\0\0\0': q = st + struct.unpack_from('<I', b, 4)[0]; nm = d[q:d.index(b'\0', q)].decode('latin1')
        else: nm = b.rstrip(b'\0').decode('latin1')
        yield o, nm, struct.unpack_from('<h', d, o + 12)[0], d[o + 16]
        i += 1 + d[o + 17]
def run(a, b): return subprocess.run([sys.executable, T, a, b], capture_output=True).returncode == 0
bad = n = 0
with tempfile.TemporaryDirectory() as t:
    for p in sys.argv[1:]:
        d = open(p, 'rb').read(); h, _, ns, *_ = struct.unpack_from('<HHIII', d, 0); nsec = struct.unpack_from('<H', d, 2)[0]
        sn = {k + 1: d[20 + 40 * k:28 + 40 * k].rstrip(b'\0').decode() for k in range(nsec)}
        cases = [('same', d, True)]; by = {}
        for o, nm, sec, cls in names(d):
            if sec > 0 and not nm.startswith('.') and (nm.startswith('$T') or cls == 2): by.setdefault((sn[sec], cls), []).append((o, nm, sec))
        for (s, _), l in by.items():
            for x, y in zip(l, l[1:]):
                if x[2] == y[2]: continue
                e = bytearray(d); e[x[0]:x[0] + 8], e[y[0]:y[0] + 8] = d[y[0]:y[0] + 8], d[x[0]:x[0] + 8]
                cases.append((f'swap {s} {x[1][:30]} {y[1][:30]}', bytes(e), False)); break
        for tag, data, want in cases:
            q = os.path.join(t, 'x.obj'); open(q, 'wb').write(data); ok = run(p, q) == want; n += 1; bad += not ok
            if not ok: print('NOT EXPECTED', os.path.basename(p), tag)
print('NEGTEST', 'FAIL' if bad else 'PASS', f'{n} cases, {bad} not as expected'); sys.exit(bool(bad))
