# pdbglob.py <pdb> <seg> <hexoff> [window]: scan the PDB symbol record stream (S_PUB32 / S_GDATA32 / S_LDATA32) for symbols near seg:off.
import sys, struct
NAME = __import__("os").environ.get("NAME"); p, seg, off = sys.argv[1], int(sys.argv[2]), int(sys.argv[3], 16); win = int(sys.argv[4], 16) if len(sys.argv) > 4 else 0
f = open(p, 'rb'); sb = f.read(56)
bs, fpm, nb, ndb, _, bma = struct.unpack('<6I', sb[32:56])
def blk(i): f.seek(i * bs); return f.read(bs)
nd = (ndb + bs - 1) // bs
f.seek(bma * bs); dblocks = struct.unpack(f'<{nd}I', f.read(4 * nd))
d = b''.join(blk(i) for i in dblocks)[:ndb]
ns = struct.unpack('<I', d[:4])[0]; sizes = struct.unpack(f'<{ns}I', d[4:4 + 4 * ns]); pos = 4 + 4 * ns; sb_ = []
for s in sizes:
    n = 0 if s == 0xFFFFFFFF else (s + bs - 1) // bs
    sb_.append(struct.unpack(f'<{n}I', d[pos:pos + 4 * n])); pos += 4 * n
def stream(i): return b''.join(blk(b) for b in sb_[i])[:sizes[i]]
dbi = stream(3); sym = struct.unpack('<H', dbi[20:22])[0]; r = stream(sym); i = 0
while i + 4 <= len(r):
    ln, k = struct.unpack('<HH', r[i:i + 4])
    if k in (0x110e, 0x110d, 0x110c):
        _, o, s = struct.unpack('<IIH', r[i + 4:i + 14]); nm = r[i + 14:i + 2 + ln].split(b'\0')[0].decode('latin1')
        if (s == seg and off - win <= o <= off + win) or (NAME and NAME in nm): print(hex(k), s, hex(o), nm, "type=0x%x" % _)
    i += 2 + ln
