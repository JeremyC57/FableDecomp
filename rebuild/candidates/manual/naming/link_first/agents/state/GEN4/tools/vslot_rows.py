#!/usr/bin/env python3
"""vslot_rows.py OUT.tsv : GEN3 (main 2026-12-21): for every candidate with a retail vftable slot (CANDIDATES.tsv vft_slots
'Class@vftable[i]'), read the retail COL offset of that vftable, find the donor (Ego_r / FableWin) vftable of the same class whose COL has the
same offset, and print the public at slot i. A slot name in a donor makes the row agent work with a real name (never generated)."""
import os, sys, csv, pickle, struct, re, json
S = os.environ['S']
exec(open(os.path.join(S, 'gen4/tools/vslot.py')).read().split("cls = sys.argv")[0])
trk = json.load(open(S + '/census/out/trk/real.json'))
R = load_pe(os.environ['FABLE_EXE'])
def col_off(rd, vt):
    b = rd(vt - 4, 4)
    if not b: return None
    c = struct.unpack('<I', b)[0]; x = rd(c, 8)
    return struct.unpack('<2I', x)[1] if x else None
def mangle(cls):   # NUISystem::CMesh -> CMesh@NUISystem@@
    p = cls.split('::'); return '@'.join(reversed(p)) + '@@'
D = []
for tag, exe, pk in (('EGO_R', os.environ['EGO_R_EXE'], 'pub_EGO_R.pkl'), ('FABLEWIN', os.environ['FABLEWIN_EXE'], 'pub_FABLEWIN.pkl')):
    pub = pickle.load(open(os.path.join(S, 'symmap_cache', pk), 'rb'))[0]; D.append((tag, pub, load_pe(exe)))
out = open(sys.argv[1], 'w'); out.write('address\tself\tstatus\tretail_vftable\tslot\tcol_offset\tdonor_names\n')
for r in csv.DictReader(open(os.environ.get('CAND', S + '/gen1/CANDIDATES.tsv')), delimiter='\t', quoting=csv.QUOTE_NONE):
    for s in [x for x in r['vft_slots'].split(';') if x]:
        m = re.match(r'(.+)@([0-9a-f]{8})\[(\d+)\]', s)
        if not m: continue
        cls, vt, i = m.group(1), int(m.group(2), 16), int(m.group(3)); off = col_off(R, vt); names = []
        for tag, pub, rd in D:
            for va, ns in pub.items():
                for n, _ in ns:
                    if n.startswith('??_7' + mangle(cls) + '6B') and col_off(rd, va) == off:
                        b = rd(va + 4 * i, 4)
                        if not b: continue
                        t = struct.unpack('<I', b)[0]; nm = [x for x, _ in pub.get(t, [])]
                        if not nm:
                            c = rd(t, 5)
                            if c and c[0] == 0xE9: t = t + 5 + struct.unpack('<i', c[1:])[0]; nm = [x for x, _ in pub.get(t, [])]
                        names.append('%s:%s' % (tag, nm[0] if len(nm) == 1 else '|'.join(nm[:3]) if nm else '?'))
        out.write('\t'.join([r['address'], r['self'], (trk.get(r['address']) or {}).get('status', '-'), '%08x' % vt, str(i), str(off), ' ; '.join(names)]) + '\n')
