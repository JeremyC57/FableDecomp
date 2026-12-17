#!/usr/bin/env python3
"""file_statics_scan.py: list the per-module (file-static) names that two PDBs both give in two or more modules.

Writes rebuild/oracles/file_statics.tsv (PLAN5 lane C, coordinator FILE_STATIC rule, 2026-12-17):
  name              the symbol name as the PDB records it (an undecorated C++ name, e.g. `WATER_MESH_VERT_SPAN_SINE`)
  egor_modules      how many Ego_r modules (objects) hold a module-scope record of that name
  fablewin_modules  the same count in FableWin
  modules           the module basenames (`Engine_Water_Patch.obj`), comma separated, sorted, those both PDBs list

A record is module scope when it sits outside every procedure / block / thunk scope of the module's symbol stream: S_LDATA32
(file statics; `-p` adds S_LPROC32, static functions). Statics local to a function are left out. Names both PDBs list in at least
2 modules are written. A name at more retail addresses than min(egor_modules, fablewin_modules) is not covered by the rule.

--one-pdb PATH (P5C_TOOLS_FS2, coordinator 2026-12-17) also writes the names only one PDB lists at module scope in 2 or more modules
(the other PDB lists them in fewer, e.g. at function scope: `mult_to_stay_off_table`, FableWin module scope, Ego_r inside DealCards) to
rebuild/oracles/file_statics_one_pdb.tsv: the same columns plus `pdb` (egor / fablewin, the PDB whose module list `modules` is). Where the
two PDBs disagree on a static's scope the tracker follows FableWin (Fable.exe is the Windows build) and notes it as one PDB.

Usage (repo root):
  python3 tools/decomp_pipeline/naming/file_statics_scan.py [-p] [--out PATH] [--one-pdb PATH] EGO_R_PDB FABLEWIN_PDB
  (or set EGOR_PDB / FABLEWIN_PDB). Reads the PDBs only; writes names and counts, never PDB bytes.
"""
import os, struct, sys, collections

DATA = {0x110c, 0x1007}              # S_LDATA32, S_LDATA32_ST
PROC = {0x110f, 0x100a}              # S_LPROC32, S_LPROC32_ST
OPEN = {0x110f, 0x1110, 0x100a, 0x100b, 0x1103, 0x0207, 0x1102, 0x0206, 0x1125, 0x1127, 0x1146, 0x1147}  # procs, blocks, thunks
CLOSE = {0x0006, 0x114f}             # S_END, S_PROC_ID_END


class Msf:
    def __init__(self, path):
        self.f = open(path, 'rb')
        sb = self.f.read(56)
        if not sb.startswith(b'Microsoft C/C++ MSF 7.00'): sys.exit('%s: not an MSF 7.00 PDB' % path)
        self.bs, _, _, ndb, _, bma = struct.unpack('<6I', sb[32:56])
        nd = (ndb + self.bs - 1) // self.bs
        self.f.seek(bma * self.bs); blocks = struct.unpack('<%dI' % nd, self.f.read(4 * nd))
        d = b''.join(self.blk(b) for b in blocks)[:ndb]
        n = struct.unpack('<I', d[:4])[0]; self.sizes = struct.unpack('<%dI' % n, d[4:4 + 4 * n]); pos = 4 + 4 * n; self.sb = []
        for s in self.sizes:
            k = 0 if s == 0xFFFFFFFF else (s + self.bs - 1) // self.bs
            self.sb.append(struct.unpack('<%dI' % k, d[pos:pos + 4 * k])); pos += 4 * k

    def blk(self, i):
        self.f.seek(i * self.bs); return self.f.read(self.bs)

    def stream(self, i):
        return b''.join(self.blk(b) for b in self.sb[i])[:self.sizes[i]]


def name_at(r, at, st):
    if st: return r[at + 1:at + 1 + r[at]].decode('latin1')
    return r[at:r.index(b'\0', at)].decode('latin1')


def scan(path, procs):
    m = Msf(path); dbi = m.stream(3); modsz = struct.unpack('<I', dbi[24:28])[0]; mi = dbi[64:64 + modsz]; i = 0
    want = DATA | (PROC if procs else set()); out = collections.defaultdict(set)
    while i + 64 <= len(mi):
        st, = struct.unpack('<H', mi[i + 34:i + 36]); symb, = struct.unpack('<I', mi[i + 36:i + 40])
        j = i + 64; mod = mi[j:mi.index(b'\0', j)].decode('latin1'); j += len(mod) + 1
        j = mi.index(b'\0', j) + 1; i = (j + 3) & ~3
        if st == 0xFFFF or st >= len(m.sizes): continue
        r = m.stream(st)[:symb]; k0 = 4; depth = 0; base = mod.replace('/', '\\').split('\\')[-1]
        while k0 + 4 <= len(r):
            ln, k = struct.unpack('<HH', r[k0:k0 + 4])
            if ln < 2: break
            if k in want and (depth == 0 or k in PROC):
                if k in DATA: nm = name_at(r, k0 + 14, k == 0x1007)
                else: nm = name_at(r, k0 + 39, k == 0x100a)
                if nm and depth == 0: out[nm].add(base)
            if k in OPEN: depth += 1
            elif k in CLOSE and depth: depth -= 1
            k0 += 2 + ln
    return out


def main():
    a = sys.argv[1:]; procs = '-p' in a; a = [x for x in a if x != '-p']; out = 'rebuild/oracles/file_statics.tsv'
    if '--out' in a: k = a.index('--out'); out = a[k + 1]; del a[k:k + 2]
    one = None
    if '--one-pdb' in a: k = a.index('--one-pdb'); one = a[k + 1]; del a[k:k + 2]
    egor = a[0] if a else os.environ.get('EGOR_PDB'); fw = a[1] if len(a) > 1 else os.environ.get('FABLEWIN_PDB')
    if not egor or not fw: sys.exit(__doc__)
    e, f = scan(egor, procs), scan(fw, procs); rows = []
    for nm in sorted(set(e) & set(f)):
        if len(e[nm]) >= 2 and len(f[nm]) >= 2:
            rows.append('%s\t%d\t%d\t%s\n' % (nm, len(e[nm]), len(f[nm]), ','.join(sorted(e[nm] & f[nm], key=str.lower))))
    with open(out, 'w', encoding='utf-8', newline='\n') as o:
        o.write('name\tegor_modules\tfablewin_modules\tmodules\n'); o.writelines(rows)
    print('file statics: %d names in 2+ modules of both PDBs -> %s (%d bytes)' % (len(rows), out, os.path.getsize(out)))
    if one:
        rows1 = []
        for nm in sorted(set(e) | set(f)):
            ne, nf = len(e.get(nm, ())), len(f.get(nm, ()))
            if (ne >= 2) == (nf >= 2): continue
            side, mods = ('egor', e[nm]) if ne >= 2 else ('fablewin', f[nm])
            rows1.append('%s\t%d\t%d\t%s\t%s\n' % (nm, ne, nf, ','.join(sorted(mods, key=str.lower)), side))
        with open(one, 'w', encoding='utf-8', newline='\n') as o:
            o.write('name\tegor_modules\tfablewin_modules\tmodules\tpdb\n'); o.writelines(rows1)
        print('one-PDB file statics: %d names in 2+ modules of one PDB only -> %s (%d bytes)' % (len(rows1), one, os.path.getsize(one)))


if __name__ == '__main__':
    main()
