#!/usr/bin/env python3
"""vt_mi_slots.py EXE OBJ RELOC_BINDINGS SELF_SYMBOLS OUT_SLOTS OUT_COL : reproducible check of the three CTextSlider vftables (P3_CTS_2).

For every ??_7CTextSlider@NUISystem@@6B<Base>@1@@ the new object defines, each slot relocation is compared with the retail vftable slot:
  EQ      the catalog (rebuild/oracles/reloc_bindings.tsv symbol->target, self_symbols.tsv address<-symbol) puts the symbol at the retail target
  NO_ROW  the catalog has no address for the symbol (no landed row defines it)
  NEQ     the catalog puts the symbol at another address
OUT_COL: per retail vftable, the RTTI Complete Object Locator at vftable-4 (offset, cdOffset) and the base class whose mdisp equals that
offset in the class hierarchy descriptor, i.e. the subobject the @@6B<Base>@ part of the name must spell.
Inputs are the gated tree (kit applied) and the object the gate built (lv/00/54/00549a00/00549a00.obj). Reads only; standard library only."""
import struct, sys, csv
csv.field_size_limit(10 ** 9)
exe, obj, rel, selfs, out_s, out_c = sys.argv[1:7]
VT = {'??_7CTextSlider@NUISystem@@6BCActionParam@1@@': 0x01248A60, '??_7CTextSlider@NUISystem@@6BCObserver@1@@': 0x01248A68,
      '??_7CTextSlider@NUISystem@@6BCUIInterface@1@@': 0x01248A8C}

def coff(p):
    d = open(p, 'rb').read()
    ns, = struct.unpack_from('<H', d, 2); pst, nsym = struct.unpack_from('<II', d, 8); so, = struct.unpack_from('<H', d, 16)
    strt = pst + nsym * 18
    def nm(b):
        if b[:4] == b'\0\0\0\0':
            o, = struct.unpack_from('<I', b, 4); e = d.index(b'\0', strt + o); return d[strt + o:e].decode('latin1')
        return b.rstrip(b'\0').decode('latin1')
    syms = {}; i = 0
    while i < nsym:
        b = d[pst + i * 18: pst + i * 18 + 18]; v, sec, typ, cls, aux = struct.unpack_from('<IhHBB', b, 8)
        syms[i] = dict(name=nm(b[:8]), value=v, sec=sec); i += 1 + aux
    secs = []
    for k in range(ns):
        h = 20 + so + k * 40; nrel, = struct.unpack_from('<H', d, h + 32); prel, = struct.unpack_from('<I', d, h + 24)
        secs.append([struct.unpack_from('<IIH', d, prel + j * 10) for j in range(nrel)])
    return secs, syms

d = open(exe, 'rb').read(); pe, = struct.unpack_from('<I', d, 0x3c); ns, = struct.unpack_from('<H', d, pe + 6); so, = struct.unpack_from('<H', d, pe + 20)
PS = [struct.unpack_from('<8sIIII', d, pe + 24 + so + i * 40) for i in range(ns)]
def u32(va):
    r = va - 0x400000
    for n, vs, a, rs, rp in PS:
        if a <= r < a + max(vs, rs): return struct.unpack_from('<I', d, rp + r - a)[0]
def cstr(va):
    r = va - 0x400000
    for n, vs, a, rs, rp in PS:
        if a <= r < a + max(vs, rs): o = rp + r - a; return d[o:d.index(b'\0', o)].decode('latin1')

cat = {}
for r in csv.DictReader(open(rel, encoding='utf-8', errors='replace'), delimiter='\t', quoting=csv.QUOTE_NONE): cat.setdefault(r['symbol'], set()).add(r['target'].lower())
for r in csv.DictReader(open(selfs, encoding='utf-8', errors='replace'), delimiter='\t', quoting=csv.QUOTE_NONE):
    if r['symbol']: cat.setdefault(r['symbol'], set()).add(r['address'].lower())

secs, syms = coff(obj); n = {}
with open(out_s, 'w') as f:
    f.write('retail_vftable\tslot\tretail_target\tobj_symbol\tcatalog_address\tverdict\n')
    for s in sorted(syms.values(), key=lambda s: VT.get(s['name'], 0)):
        if s['name'] not in VT or s['sec'] <= 0: continue
        for off, si, t in sorted(r for r in secs[s['sec'] - 1] if r[0] >= s['value']):
            slot = (off - s['value']) // 4; tgt = '%08x' % u32(VT[s['name']] + 4 * slot); sym = syms[si]['name']; c = cat.get(sym, set())
            v = 'EQ' if tgt in c else 'NO_ROW' if not c else 'NEQ'; n[v] = n.get(v, 0) + 1
            f.write('%08x\t%d\t%s\t%s\t%s\t%s\n' % (VT[s['name']], slot, tgt, sym, ','.join(sorted(c)), v))
with open(out_c, 'w') as f:
    f.write('retail_vftable\tobj_name\tcol_address\tcol_offset\tcol_cdoffset\tcomplete_type\tsubobject_base_at_offset\n')
    for name, va in sorted(VT.items(), key=lambda kv: kv[1]):
        col = u32(va - 4); sig, off, cdo, td, chd = (u32(col + 4 * k) for k in range(5))
        nb, arr = u32(chd + 8), u32(chd + 12); base = []
        for k in range(1, nb):                                   # entry 0 is the complete class itself
            bcd = u32(arr + 4 * k); mdisp = u32(bcd + 8)
            if mdisp == off and u32(bcd + 12) == 0xFFFFFFFF: base.append(cstr(u32(bcd) + 8))
        f.write('%08x\t%s\t%08x\t0x%x\t%d\t%s\t%s\n' % (va, name, col, off, cdo, cstr(td + 8), ' | '.join(base)))
print('slots', n)
