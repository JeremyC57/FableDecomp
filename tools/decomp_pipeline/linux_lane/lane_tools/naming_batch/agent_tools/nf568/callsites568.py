#!/usr/bin/env python3
"""callsites568.py <target hex> : retail E8/E9 rel32 call/jump sites to the target, mapped to the landed rows whose catalog range covers
them (catalog address + length from auto-re-candidates.tsv; landed = build_candidates.ps1 Source)."""
import sys, struct, os, csv
sys.path.insert(0, '/home/user/FableDecomp/tools/decomp_pipeline')
os.chdir('/home/user/FableDecomp')
import naming_status as ns
T = int(sys.argv[1], 16)
d = open(os.environ['FABLE_EXE'], 'rb').read()
pe = struct.unpack_from('<I', d, 0x3C)[0]; nsec = struct.unpack_from('<H', d, pe + 6)[0]; osz = struct.unpack_from('<H', d, pe + 20)[0]
base = struct.unpack_from('<I', d, pe + 24 + 28)[0]; so = pe + 24 + osz
sites = []
for i in range(nsec):
    nm, vs, va, rs, ro = struct.unpack_from('<8sIIII', d, so + 40 * i)
    ch = struct.unpack_from('<I', d, so + 40 * i + 36)[0]
    if not ch & 0x20: continue
    sec = d[ro:ro + rs]
    for off in range(len(sec) - 5):
        if sec[off] in (0xE8, 0xE9):
            rel = struct.unpack_from('<i', sec, off + 1)[0]; src = base + va + off
            if src + 5 + rel == T: sites.append((src, 'call' if sec[off] == 0xE8 else 'jmp'))
csv.field_size_limit(10**9)
cat = []
for r in csv.DictReader(open('rebuild/oracles/auto-re-candidates.tsv', encoding='utf-8-sig'), delimiter='\t'):
    try: cat.append((int(r['address'], 16), int(r['length']), r['name']))
    except: pass
cat.sort()
ent = ns.landed_rows()
import bisect
keys = [c[0] for c in cat]
for s, k in sites:
    i = bisect.bisect_right(keys, s) - 1
    own = [c for c in cat[max(0, i - 3):i + 1] if c[0] <= s < c[0] + c[1]]
    o = own[-1] if own else None
    a = '%08x' % o[0] if o else '-'
    print('%08x\t%s\t%s\t%s\t%s' % (s, k, a, 'LANDED' if a in ent else 'not_landed', o[2] if o else '-'))
