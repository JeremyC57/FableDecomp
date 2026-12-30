#!/usr/bin/env python3
"""cut_oracle.py <oracle without bytes> <out oracle.tsv>: re-cut an agent hand-back oracle (address, name, length, bytes_note) into the
vland format (address, name, length, bytes) from the retail Fable.exe named by $FABLE_EXE (lane env). The output holds retail bytes:
write it to scratch only, never into the repo."""
import os, struct, sys
exe = open(os.environ["FABLE_EXE"], "rb").read()
pe = struct.unpack_from("<I", exe, 0x3c)[0]; n = struct.unpack_from("<H", exe, pe + 6)[0]; oh = struct.unpack_from("<H", exe, pe + 20)[0]
def rd(va, ln):
    rva = va - 0x400000
    for i in range(n):
        nm, vs, vaddr, rs, ro = struct.unpack_from("<8sIIII", exe, pe + 24 + oh + 40 * i)
        if vaddr <= rva < vaddr + vs: return exe[ro + rva - vaddr:ro + rva - vaddr + ln]
    raise SystemExit("address outside every section: %x" % va)
src, dst = sys.argv[1], sys.argv[2]
out = ["address\tname\tlength\tbytes"]
for l in open(src, encoding="utf-8").read().splitlines()[1:]:
    c = l.split("\t"); out.append("\t".join([c[0], c[1], c[2], rd(int(c[0], 16), int(c[2])).hex()]))
open(dst, "w").write("\n".join(out) + "\n"); print(len(out) - 1, "rows")
