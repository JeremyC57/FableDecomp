# pdblines.py PDB OBJSUBSTR VA... : C11 line records of one module: which source file covers each VA (seg 1 assumed at 0x401000)
import sys, struct
sys.path.insert(0, sys.argv[4] if False else '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/wt_p3/tools/decomp_pipeline/linux_lane/lane_tools/plan4_lane/p4a/vft1/pdb')
import msf
pdb, sub = sys.argv[1], sys.argv[2].lower(); vas = [int(a, 16) for a in sys.argv[3:]]
ns, out, read = msf.streams(pdb); dbi = read(3)
modsz = struct.unpack_from('<I', dbi, 24)[0]; p = 64; end = 64 + modsz
while p < end:
    flags, mstream, symsz, c11sz, c13sz = struct.unpack_from('<HHIII', dbi, p + 4 + 28)
    q = p + 4 + 28 + 2 + 2 + 4 + 4 + 4 + 2 + 2 + 4 + 4 + 4
    n1 = dbi.index(b'\0', q); name = dbi[q:n1].decode('latin1'); n2 = dbi.index(b'\0', n1 + 1)
    p = (n2 + 1 + 3) & ~3
    if sub not in name.lower() or mstream == 0xffff: continue
    m = read(mstream); L = m[symsz:symsz + c11sz]; print('module', name, 'c11', c11sz, 'c13', c13sz)
    cfile, cseg = (0, 0) if not L else struct.unpack_from('<HH', L, 0)
    if L:
      pass
    bases = struct.unpack_from('<%dI' % cfile, L, 4) if L else ()
    if False:
      cfile, cseg = struct.unpack_from('<HH', L, 0); bases = struct.unpack_from('<%dI' % cfile, L, 4)
    for b in bases:
        fseg = struct.unpack_from('<H', L, b)[0]; lnb = struct.unpack_from('<%dI' % fseg, L, b + 4)
        se = struct.unpack_from('<%dI' % (2 * fseg), L, b + 4 + 4 * fseg); no = b + 4 + 12 * fseg
        nl = L[no]; fname = L[no + 1:no + 1 + nl].decode('latin1')
        for k, lb in enumerate(lnb):
            seg, cp = struct.unpack_from('<HH', L, lb); offs = struct.unpack_from('<%dI' % cp, L, lb + 4); lns = struct.unpack_from('<%dH' % cp, L, lb + 4 + 4 * cp)
            for va in vas:
                o = va - 0x401000
                hits = [(offs[i], lns[i]) for i in range(cp) if o <= offs[i] < o + 0x40]
                if hits: print('%08x' % va, fname, 'lines', [x[1] for x in hits][:8])
    C = m[symsz + c11sz: symsz + c11sz + c13sz]
    names = None
    for k in range(ns):
        if out[k][0] > 12:
            h = read(k)[:4]
            if h == b'\xfe\xef\xfe\xef': names = read(k); break
    sbase = 12
    chk = {}; lines = []
    i = 0
    while i + 8 <= len(C):
        t, ln = struct.unpack_from('<II', C, i); body = C[i + 8:i + 8 + ln]; i += 8 + ((ln + 3) & ~3)
        if t == 0xF4: chk = body
        elif t == 0xF2:
            off, seg, fl, cb = struct.unpack_from('<IHHI', body, 0); j = 12
            while j < len(body):
                fid, nl, cbb = struct.unpack_from('<III', body, j)
                ls = [struct.unpack_from('<II', body, j + 12 + 8 * x) for x in range(nl)]
                lines.append((off, cb, fid, [(a, b & 0xffffff) for a, b in ls])); j += cbb
    for va in vas:
        o = va - 0x401000
        for off, cb, fid, ls in lines:
            if off <= o < off + cb:
                so = struct.unpack_from('<I', chk, fid)[0]; e = names.index(b'\0', sbase + so)
                print('%08x' % va, names[sbase + so:e].decode('latin1'), 'lines', [b for a, b in ls][:6])
    print('nblocks', len(lines), 'first', [(hex(l[0]), l[1]) for l in lines[:3]], 'names', names is not None)
