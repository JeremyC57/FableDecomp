# c13lines.py PDB OBJSUBSTR VA... : C13 line records (DEBUG_S_LINES) of matching modules: source file + lines covering each VA (seg 1 at 0x401000)
import sys, struct
sys.path.insert(0, '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/wt_p3/tools/decomp_pipeline/linux_lane/lane_tools/plan4_lane/p4a/vft1/pdb')
import msf
pdb, sub = sys.argv[1], sys.argv[2].lower(); vas = [int(a, 16) for a in sys.argv[3:]]
ns, out, read = msf.streams(pdb)
# /names via PDB info stream named-stream map
info = read(1); p = 28; cb = struct.unpack_from('<I', info, p)[0]; strbuf = info[p+4:p+4+cb]; p += 4 + cb
size, cap = struct.unpack_from('<II', info, p); p += 8
npw = struct.unpack_from('<I', info, p)[0]; present = struct.unpack_from('<%dI' % npw, info, p+4); p += 4 + 4*npw
ndw = struct.unpack_from('<I', info, p)[0]; p += 4 + 4*ndw
names_sn = None
for i in range(cap):
    if present[i // 32] >> (i % 32) & 1:
        k, v = struct.unpack_from('<II', info, p); p += 8
        nm = strbuf[k:strbuf.index(b'\0', k)]
        if nm == b'/names': names_sn = v
nst = read(names_sn); nbuf_len = struct.unpack_from('<I', nst, 8)[0]; nbuf = nst[12:12+nbuf_len]
def sname(o): return nbuf[o:nbuf.index(b'\0', o)].decode('latin1')
dbi = read(3); modsz = struct.unpack_from('<I', dbi, 24)[0]; p = 64; end = 64 + modsz
while p < end:
    flags, mstream, symsz, c11sz, c13sz = struct.unpack_from('<HHIII', dbi, p + 32)
    q = p + 64; n1 = dbi.index(b'\0', q); name = dbi[q:n1].decode('latin1'); n2 = dbi.index(b'\0', n1 + 1); p = (n2 + 1 + 3) & ~3
    if sub not in name.lower() or mstream == 0xffff or not c13sz: continue
    m = read(mstream); C = m[symsz + c11sz: symsz + c11sz + c13sz]
    files = {}; lines = []; o = 0
    while o + 8 <= len(C):
        t, ln = struct.unpack_from('<II', C, o); body = C[o+8:o+8+ln]; o += 8 + ((ln + 3) & ~3)
        if t == 0xF4:
            k = 0
            while k + 6 <= len(body):
                off, cbk, typ = struct.unpack_from('<IBB', body, k); files[k] = sname(off); k = (k + 6 + cbk + 3) & ~3
        elif t == 0xF2:
            offc, segc, fl, cbc = struct.unpack_from('<IHHI', body, 0); k = 12
            while k + 12 <= len(body):
                fid, nl, cbb = struct.unpack_from('<III', body, k)
                ls = [struct.unpack_from('<II', body, k + 12 + 8*j) for j in range(nl)]
                lines.append((segc, offc, cbc, fid, [(a, b & 0xffffff) for a, b in ls])); k += cbb
    for va in vas:
        o2 = va - 0x401000
        for segc, offc, cbc, fid, ls in lines:
            if segc == 1 and offc <= o2 < offc + max(cbc, 1):
                print(name, '%08x' % va, files.get(fid, fid), 'proc@%08x' % (offc + 0x401000), 'lines', [b for a, b in ls][:10])
