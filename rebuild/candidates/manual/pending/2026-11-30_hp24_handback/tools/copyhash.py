#!/usr/bin/env python3
"""copyhash.py <out.tsv> <symbol> <retail_hex_addr> <retail_len> <obj...>: HP11 item 3. Every copy of <symbol> each object defines:
size, kind (COMDAT selection or strong), sha1 of its bytes with its relocation fields (4 bytes each) masked, and EQ / NEQ against the
retail bytes at <addr> masked at the same fields (EQ needs the copy's size == <retail_len>); NOADDR is not used (the address is given).
Its relocation targets are listed (symbol names, so a copy that calls a different callee shows). No bytes are written. python3 -I -B."""
import sys, os, hashlib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import pk_all as K
out, sym, addr, n = sys.argv[1], sys.argv[2], int(sys.argv[3], 16), int(sys.argv[4]); objs = sys.argv[5:]
ret = K.rd(addr, n); o = open(out, 'w'); o.write('row\tcopies\tsize\tkind\tmasked_sha1\tverdict\trelocs\n')
for p in objs:
    row = os.path.basename(p)[:8]
    if not os.path.exists(p): o.write(f'{row}\t-\t-\t-\t-\tNO_OBJECT\t-\n'); continue
    syms, secs, raw, relocs = K.coff(p); fs = K.functions(syms, secs)
    if sym not in fs: o.write(f'{row}\t0\t-\t-\t-\tNO_COPY\t-\n'); continue
    sec, st, en, cls = fs[sym]; b = bytearray(raw(sec)[st:en]); rl = [(off - st, nm) for off, nm, ty in relocs(sec) if st <= off < en]
    r2 = bytearray(ret) if len(ret) == len(b) else None
    for off, _ in rl:
        b[off:off + 4] = b'\0' * 4
        if r2 is not None: r2[off:off + 4] = b'\0' * 4
    sel = secs[sec]['sel']; kind = {2: 'pickany', 1: 'nodup'}.get(sel, f'comdat{sel}' if sel else 'strong')
    v = 'EQ' if (r2 is not None and bytes(b) == bytes(r2)) else 'NEQ'
    o.write(f'{row}\t1\t{len(b)}\t{kind}\t{hashlib.sha1(bytes(b)).hexdigest()[:12]}\t{v}\t{",".join(nm for _, nm in rl)}\n')
