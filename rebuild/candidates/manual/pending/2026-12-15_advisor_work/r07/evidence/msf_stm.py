# msf_stm.py <pdb> <name>: read the MSF 7.0 TPI stream (2) and decode every field-list member record whose name is <name>
import sys, struct
f = open(sys.argv[1], 'rb'); want = sys.argv[2].encode()
sb = f.read(1024); assert sb[:24] == b'Microsoft C/C++ MSF 7.00', sb[:32]
bs, fbm, nblk, dirbytes, _, bmaddr = struct.unpack_from('<6I', sb, 32)
def blk(i): f.seek(i * bs); return f.read(bs)
ndirblk = (dirbytes + bs - 1) // bs
# block map: list of directory block indices, may itself span several blocks
nmap = (ndirblk * 4 + bs - 1) // bs
mapdata = b''.join(blk(i) for i in struct.unpack_from('<%dI' % nmap, sb, 52))   # the superblock holds the pages of the directory page list
dirblocks = struct.unpack_from('<%dI' % ndirblk, mapdata, 0)
d = b''.join(blk(i) for i in dirblocks)[:dirbytes]
ns = struct.unpack_from('<I', d, 0)[0]; sizes = struct.unpack_from('<%dI' % ns, d, 4); p = 4 + 4 * ns; streams = []
for s in sizes:
    n = 0 if s == 0xffffffff else (s + bs - 1) // bs
    streams.append(struct.unpack_from('<%dI' % n, d, p)); p += 4 * n
tpi = b''.join(blk(i) for i in streams[2])[:sizes[2]]
ver, hdr, tib, tie, nbytes = struct.unpack_from('<5I', tpi, 0)
print('TPI version', ver, 'types', hex(tib), '..', hex(tie))
i = 0
while True:
    i = tpi.find(want + b'\0', i)
    if i < 0: break
    # LF_STMEMBER 0x150e: kind u16, attr u16, type u32, name;  LF_MEMBER 0x150d: kind, attr, type, offset(numeric), name
    for back, kinds in ((8, (0x150e,)),):
        k, attr, ti = struct.unpack_from('<HHI', tpi, i - back)
        if k in kinds:
            acc = {1: 'private', 2: 'protected', 3: 'public'}.get(attr & 3)
            print(f'offset {i:#x}: kind {k:#06x} (LF_STMEMBER) attr {attr:#06x} access {acc} type {ti:#x}')
    i += 1
# resolve: the field list holding each hit and the class that owns that field list; the member's type record
recs = []; off = hdr; ti = tib
while off < len(tpi) and ti < tie:
    ln, kind = struct.unpack_from('<HH', tpi, off); recs.append((ti, kind, off, ln)); off += 2 + ln; ti += 1
byti = {r[0]: r for r in recs}
def clsname(r):
    ti, kind, o, ln = r
    if kind in (0x1504, 0x1505):   # LF_CLASS / LF_STRUCTURE: count u16, prop u16, field u32, derived u32, vshape u32, size (numeric), name
        cnt, prop, fld, der, vsh = struct.unpack_from('<HHIII', tpi, o + 4); p = o + 4 + 16
        leaf = struct.unpack_from('<H', tpi, p)[0]; p += 2 + ({0x8002: 2, 0x8003: 4, 0x8004: 4}.get(leaf, 0) if leaf >= 0x8000 else 0)
        return fld, prop, tpi[p:tpi.index(b'\0', p)].decode('latin1')
    return None
i = 0
while True:
    i = tpi.find(want + b'\0', i)
    if i < 0: break
    k, attr, mti = struct.unpack_from('<HHI', tpi, i - 8)
    if k == 0x150e:
        fl = [r for r in recs if r[2] <= i < r[2] + 2 + r[3]][0]
        owners = [clsname(r) for r in recs if r[1] in (0x1504, 0x1505) and clsname(r) and clsname(r)[0] == fl[0]]
        mt = clsname(byti[mti]) if mti in byti else None
        print(f'  field list {fl[0]:#x} owned by {[o[2] for o in owners]}; member type {mti:#x} = {mt[2] if mt else "?"}')
    i += 1
