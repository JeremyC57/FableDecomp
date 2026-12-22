#!/usr/bin/env python3
"""comdat_cmp.py: switch-table labels `$L<number>` in the function's own section compare by offset, every other target by name."""
import os, struct, subprocess, sys, tempfile
TOOL = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'comdat_cmp.py')
def obj(path, label, off, sec=1, callee='_g'):
    """one COMDAT .text (8 bytes) defining _f, a second section .text, one label symbol, one external; relocations at +0 (label) and +4 (external)"""
    raw = b'\x90' * 8; nsec = 2; hdr = 20 + 40 * nsec; rel = hdr + 16; symp = rel + 20
    s = lambda name, ptr, rp, nr: struct.pack('<8sIIIIIIHHI', name, 0, 0, 8, ptr, rp, 0, nr, 0, 0x60501020)
    sym = lambda name, val, se, cls, aux=0: struct.pack('<8sIhHBB', name.encode(), val, se, 0, cls, aux)
    aux = struct.pack('<IHHIHB3x', 8, 1, 0, 0, 0, 2)
    syms = sym('.text', 0, 1, 3, 1) + aux + sym('_f', 0, 1, 2) + sym(label, off, sec, 6) + sym(callee, 0, 0, 2)
    d = struct.pack('<HHIIIHH', 0x14c, nsec, 0, symp, 5, 0, 0) + s(b'.text', hdr, rel, 2) + s(b'.text', hdr + 8, 0, 0) + raw + raw
    d += struct.pack('<IIH', 0, 3, 6) + struct.pack('<IIH', 4, 4, 20) + syms + struct.pack('<I', 4)
    open(path, 'wb').write(d)
def run(a, b):
    with tempfile.TemporaryDirectory() as t:
        x, y = os.path.join(t, 'a.obj'), os.path.join(t, 'b.obj'); obj(x, *a[:2], **a[2]); obj(y, *b[:2], **b[2])
        p = subprocess.run([sys.executable, '-B', TOOL, '_f', x, y], capture_output=True, text=True); return p.returncode, p.stdout.split('\n')[-2]
CASES = [('other number, same offset', ('$L10', 4, {}), ('$L77', 4, {}), (0, 'IDENTICAL')),
         ('same number, other offset', ('$L10', 4, {}), ('$L10', 6, {}), (1, 'DIFFERENT')),
         ('other number, label in another section', ('$L10', 4, dict(sec=2)), ('$L77', 4, dict(sec=2)), (1, 'DIFFERENT')),
         ('label in own section against another section', ('$L10', 4, {}), ('$L10', 4, dict(sec=2)), (1, 'DIFFERENT')),
         ('another callee', ('$L10', 4, {}), ('$L10', 4, dict(callee='_h')), (1, 'DIFFERENT')),
         ('a name that only starts like a label', ('$Lx1', 4, {}), ('$Lx2', 4, {}), (1, 'DIFFERENT'))]
bad = 0
for n, a, b, want in CASES:
    got = run(a, b); ok = got == want; bad += not ok; print('ok  ' if ok else 'FAIL', n, got)
print(f'{len(CASES)} cases, {bad} failed'); sys.exit(1 if bad else 0)
