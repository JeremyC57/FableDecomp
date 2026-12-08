#!/usr/bin/env python3
"""vtslots.py <obj> <exe> <retail_vtable_hex>... -- print our ??_7 tables' slot symbols and the retail tables' slot addresses."""
import sys, re, subprocess, struct
obj, exe = sys.argv[1], sys.argv[2]
out = subprocess.run(['objdump', '-t', obj], capture_output=True, text=True).stdout
vt = {}
for m in re.finditer(r'\(sec\s+(\d+)\).*\(scl\s+2\).*0x[0-9a-f]+ (\?\?_7\S+)', out): vt[int(m.group(1))] = m.group(2)
r = subprocess.run(['objdump', '-r', '-j', '.rdata', obj], capture_output=True, text=True).stdout
# objdump -r groups by section in order; map by section order index
secs = [l for l in subprocess.run(['objdump', '-h', obj], capture_output=True, text=True).stdout.split('\n') if re.match(r'\s+\d+ ', l)]
blocks = r.split('RELOCATION RECORDS FOR [.rdata]:')[1:]
rd_idx = [int(l.split()[0]) + 1 for l in secs if l.split()[1] == '.rdata']
for idx, b in zip(rd_idx, blocks):
    if idx in vt:
        syms = re.findall(r'^[0-9a-f]+ dir32\s+(\S+)', b, re.M)
        print(vt[idx][:70], '|', ' '.join(s[:60] for s in syms))
d = open(exe, 'rb').read()
pe = struct.unpack_from('<I', d, 0x3c)[0]; ns = struct.unpack_from('<H', d, pe + 6)[0]; so = struct.unpack_from('<H', d, pe + 20)[0]
S = [struct.unpack_from('<IIII', d, pe + 24 + so + 40 * i + 8) for i in range(ns)]
def rdm(va, n):
    rva = va - 0x400000
    for vs, vaddr, rs, ro in S:
        if vaddr <= rva < vaddr + rs: return d[ro + rva - vaddr:ro + rva - vaddr + n]
for v in sys.argv[3:]:
    print('retail', v, ' '.join(hex(x) for x in struct.unpack('<8I', rdm(int(v, 16), 32))))
