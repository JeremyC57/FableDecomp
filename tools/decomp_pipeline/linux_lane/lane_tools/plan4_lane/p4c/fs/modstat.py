# modstat.py PDB NAME...: per-module S_LDATA32/S_GDATA32 (new and _ST) records whose name contains a NAME; prints kind module seg off name
import sys, struct
p = sys.argv[1]; names = sys.argv[2:]
f = open(p, 'rb'); sb = f.read(56)
bs, fpm, nb, ndb, _, bma = struct.unpack('<6I', sb[32:56])
def blk(i): f.seek(i * bs); return f.read(bs)
nd = (ndb + bs - 1) // bs
f.seek(bma * bs); dblocks = struct.unpack(f'<{nd}I', f.read(4 * nd))
d = b''.join(blk(i) for i in dblocks)[:ndb]
ns = struct.unpack('<I', d[:4])[0]; sizes = struct.unpack(f'<{ns}I', d[4:4 + 4 * ns]); pos = 4 + 4 * ns; sbl = []
for s in sizes:
    n = 0 if s == 0xFFFFFFFF else (s + bs - 1) // bs
    sbl.append(struct.unpack(f'<{n}I', d[pos:pos + 4 * n])); pos += 4 * n
def stream(i): return b''.join(blk(b) for b in sbl[i])[:sizes[i]]
dbi = stream(3); modsz = struct.unpack('<I', dbi[24:28])[0]; mi = dbi[64:64 + modsz]; i = 0
KIND = {0x110c: 'LDATA32', 0x110d: 'GDATA32', 0x1007: 'LDATA32_ST', 0x1008: 'GDATA32_ST', 0x1201: 'LDATA32_ST2', 0x1202: 'GDATA32_ST2'}
while i + 64 <= len(mi):
    st, = struct.unpack('<H', mi[i + 34:i + 36]); symb, = struct.unpack('<I', mi[i + 36:i + 40])
    j = i + 64; mod = mi[j:mi.index(b'\0', j)].decode('latin1'); j += len(mod) + 1
    obj = mi[j:mi.index(b'\0', j)]; j += len(obj) + 1; i = (j + 3) & ~3
    if st == 0xFFFF or st >= len(sizes): continue
    r = stream(st)[:symb]; k0 = 4
    while k0 + 4 <= len(r):
        ln, k = struct.unpack('<HH', r[k0:k0 + 4])
        if ln < 2: break
        if k in KIND:
            t, o, s = struct.unpack('<IIH', r[k0 + 4:k0 + 14])
            if k in (0x110c, 0x110d): nm = r[k0 + 14:k0 + 2 + ln].split(b'\0')[0]
            else: nm = r[k0 + 15:k0 + 15 + r[k0 + 14]]
            nm = nm.decode('latin1')
            if any(n in nm for n in names): print(KIND[k], mod.split('\\')[-1], s, hex(o), nm, sep='\t')
        k0 += 2 + ln
