#!/usr/bin/env python3
"""slotcheck506.py <b> [<b>...]: the RHP7-10 slot rule per self of a virtual-letter batch (NF505 evidence SLOT_CHECK_ALL46.tsv, by script
here): the address sits at one slot index in every vftable of rebuild/manifest/rtti-vtables-full.tsv that holds it, and every holder
class is the self's class (scope from the new PDB mangling) or derives from it (ghidra_out/rtti_bases.tsv `all`). Writes
batches/<b>/evidence/SLOT_CHECK.tsv."""
import os, sys, csv, collections
R = '/home/user/FableDecomp'; W = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
hold = collections.defaultdict(list)
for r in csv.DictReader(open(f'{R}/rebuild/manifest/rtti-vtables-full.tsv'), delimiter='\t'): hold[r['func_va'].lower()].append((r['class'], r['slot']))
bases = {}
for r in csv.DictReader(open(f'{R}/ghidra_out/rtti_bases.tsv'), delimiter='\t'):
    bases[r['class']] = {x.rsplit('@', 1)[0] for x in r['all'].split(';') if x}
def cls(sym):
    body = sym[1:].split('@@')[0].split('@')   # ?Name@C@N@@... -> [Name, C, N]
    return '::'.join(reversed(body[1:]))
for b in sys.argv[1:]:
    B = f'{W}/batches/{b}'; out = []
    for l in open(f'{B}/selfren.tsv').read().splitlines():
        a, old, new = l.split('\t')[:3]; c = cls(new); h = hold.get(a, [])
        slots = sorted({s for _, s in h}); bad = sorted({k for k, _ in h if k != c and c not in bases.get(k, set())})
        v = 'OK' if h and len(slots) == 1 and not bad else ('NO_HOLDER' if not h else 'FAIL')
        out.append((a, c, str(len(h)), ','.join(slots), ','.join(bad) or '-', v))
    with open(f'{B}/evidence/SLOT_CHECK.tsv', 'w') as o:
        o.write('address\tself_class\tholders\tslot_indexes\tholders_not_self_or_derived\tverdict\n' + ''.join('\t'.join(r) + '\n' for r in out))
    print(b, collections.Counter(r[5] for r in out))
