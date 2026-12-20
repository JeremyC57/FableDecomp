# odiff.py OBJ ADDR LEAFSUBSTR : side-by-side disasm of built leaf vs retail
import sys, os
sys.path.insert(0, os.environ['S']+'/p9_cx1/proot_c/tools/decomp_pipeline'); sys.path.insert(0, os.path.dirname(__file__))
import verify_and_land as V, xdis
obj, a, leaf = sys.argv[1], int(sys.argv[2],16), sys.argv[3]
r = V.obj_text(obj, leaf)
b = r[0] if isinstance(r, tuple) else r
if isinstance(b, dict): b = b.get('text') or b.get('bytes')
ret = xdis.rd(a, len(b))
A = list(xdis.md.disasm(bytes(b), 0)); B = list(xdis.md.disasm(ret, 0))
for i in range(max(len(A), len(B))):
    x = A[i] if i < len(A) else None; y = B[i] if i < len(B) else None
    sx = '%04x %s %s' % (x.address, x.mnemonic, x.op_str) if x else ''
    sy = '%04x %s %s' % (y.address, y.mnemonic, y.op_str) if y else ''
    m = ' ' if (x and y and x.bytes == y.bytes) else '*'
    print('%s %-45s | %s' % (m, sx, sy))
