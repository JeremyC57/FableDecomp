#!/usr/bin/env python3
"""dif.py OBJ ADDR [symbol substr] : disassemble the leaf COMDAT (largest .text section defining a symbol with substr, default the biggest)
next to retail bytes; prints only differing lines (relocation fields masked)."""
import sys, os, subprocess, tempfile
W = os.environ['W']; sys.path.insert(0, os.path.join(W, 'tools/decomp_pipeline/linux_lane/lane_tools/coordinator')); sys.path.insert(0, os.path.join(W, 'tools/decomp_pipeline/linux_lane/lane_tools/pk_all'))
from objeq_rename import coff
import pk_all
secs, syms = coff(sys.argv[1]); a = int(sys.argv[2], 16); flt = sys.argv[3] if len(sys.argv) > 3 else ''
best = None
for s in syms.values():
    if s['cls'] == 2 and s['sec'] > 0 and flt in s['name'] and secs[s['sec'] - 1]['name'].startswith('.text'):
        if best is None or secs[s['sec'] - 1]['size'] > secs[best['sec'] - 1]['size']: best = s
sec = secs[best['sec'] - 1]; raw = bytearray(sec['raw']); n = len(raw)
ret = bytearray(pk_all.rd(a, n))
for off, si, typ in sec['rel']:
    for k in range(4):
        if off + k < n: raw[off + k] = 0; ret[off + k] = 0
print(best['name'][:100], 'size', n)
def dis(b, base):
    f = tempfile.NamedTemporaryFile(delete=False); f.write(b); f.close()
    o = subprocess.run(['objdump', '-D', '-b', 'binary', '-mi386', '-M', 'intel', '--adjust-vma=%d' % base, f.name], capture_output=True, text=True).stdout
    return [l.split('\t', 2)[-1].strip() for l in o.splitlines() if ':\t' in l]
x, y = dis(bytes(raw), 0), dis(bytes(ret), 0)
import difflib
for l in difflib.unified_diff(y, x, 'retail', 'obj', n=2, lineterm=''): print(l)
