#!/usr/bin/env python3
"""gtable.py TDIR : Q3 ruling. Per G row (deleting-destructor body): every pointer to it in .rdata / .data, the vftable it sits in
(RTTI manifest slot, else the raw table start) and that vftable's RTTI class (complete object locator at vftable-4). -> TDIR/G_VTABLES.tsv"""
import os, sys, csv, pickle, struct, collections
S = os.environ['S']; TD = sys.argv[1]
I = pickle.load(open(os.environ.get('IDX', S + '/gen1/idx_new/idx.pkl'), 'rb'))
d = open(os.environ['FABLE_EXE'], 'rb').read(); pe = struct.unpack_from('<I', d, 0x3c)[0]; ns = struct.unpack_from('<H', d, pe + 6)[0]
oh = struct.unpack_from('<H', d, pe + 20)[0]; secs = []
for i in range(ns):
    o = pe + 24 + oh + 40 * i; vs, va, rs, ro = struct.unpack_from('<IIII', d, o + 8); secs.append((va + 0x400000, rs, ro))
def rd(va, n):
    for a, rs, ro in secs:
        if a <= va < a + rs: return d[ro + va - a: ro + va - a + n]
    return b''
def cstr(va):
    b = rd(va, 300); return b[:b.index(b'\0')].decode('latin1') if b'\0' in b else ''
def rtti_class(vt):
    try:
        col = struct.unpack('<I', rd(vt - 4, 4))[0]; sig, off, cdo, td = struct.unpack('<4I', rd(col, 16))
        return cstr(td + 8) if sig == 0 else ''
    except Exception: return ''
rows = [r for r in csv.DictReader(open(TD + '/CLASSES.tsv'), delimiter='\t') if r['class'] == 'G']
with open(TD + '/G_VTABLES.tsv', 'w') as f:
    f.write('address\tself\tdata_refs\tvftable_slots\trtti_classes\tcode_callers\n')
    c = collections.Counter()
    for r in rows:
        a = int(r['address'], 16)
        drefs = [x for x in I['xabs'].get(a, []) if x[0] in ('.rdata', '.data')]
        slots = []; classes = set()
        for cls, vt, slot, td, off in I['vslots'].get(a, []): slots.append('%08x[%d]' % (vt, slot)); classes.add(cls)
        for q, slot in I['rdtab'].get(a, []):
            k = rtti_class(q); slots.append('%08x[%d]' % (q, slot))
            if k: classes.add(k)
        callers = sorted({'%08x' % x[2] for x in I['xcall'].get(a, []) if x[2]})
        c['callers' if callers else 'no callers'] += 1
        c['with class' if classes else ('table, no RTTI' if slots else ('data ref only' if drefs else 'no data ref'))] += 1
        f.write('%s\t%s\t%s\t%s\t%s\t%s\n' % (r['address'], r['self'], ' '.join('%s:%08x' % (x[0], x[1]) for x in drefs)[:300], ' '.join(slots)[:300], ' '.join(sorted(classes))[:300], ' '.join(callers)[:200]))
print(dict(c))
