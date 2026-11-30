"""rank_bases.py <VIRT77_HP9.tsv> <out.tsv>: HP10 item 1. Rank the retail bases (every RTTI ancestor of a BODY_BASE_SHORT class) by
the BODY_BASE_SHORT classes and the rtti_identified addresses (OPEN.tsv) in the primary vftables of classes beneath them (the base
itself included). Also: the base's primary slot count, how many of its slots are named (PDB), its own direct base. Repo root."""
import sys, csv, collections
import os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import vtlib as V
rows = list(csv.DictReader(open(sys.argv[1]), delimiter='\t'))
# best body per address (vtcheck9 writes one line per body): an address is BODY_BASE_SHORT only when no body of it reads better
ORDER = ['OVERRIDE', 'APPEND', 'UNNAMED', 'SLOT_MISMATCH', 'NOT_NAMED_GAP', 'BODY_BASE_SHORT', 'NO_VFPTR', 'COMPLEX_CONDITION', 'PROBE_FAIL', 'NO_HEADER', 'NOT_IN_OWN_VFTABLE']
best = {}
for r in rows:
    v = r['verdict']; a = r['address']
    if a not in best or ORDER.index(v) < ORDER.index(best[a][0]): best[a] = (v, r['class'])
short = {}
for a, (v, c) in best.items():
    if v == 'BODY_BASE_SHORT': short.setdefault(c, set()).add(a)
print('BODY_BASE_SHORT addresses', sum(len(x) for x in short.values()), 'classes', len(short))
# a class is BODY_BASE_SHORT when every body says so (best body): drop a class that has any OVERRIDE/APPEND body
cands = set()
for c in short: cands |= set(V.ALLB.get(c, []))
desc = collections.defaultdict(set)
for c, bl in V.ALLB.items():
    for b in bl: desc[b].add(c)
out = open(sys.argv[2], 'w'); out.write('base\tn_short_classes\tshort_classes\tn_short_addrs\tn_rtti_identified_beneath\tn_primary_slots\tn_named\tfirst_unnamed\tdirect_base\n')
res = []
for b in cands:
    under = desc[b] | {b}
    sc = sorted(c for c in short if c in under and c != b)
    na = sum(len(short[c]) for c in sc)
    rid = set()
    for c in under:
        va, sl = V.primary(c)
        for f in sl.values():
            if V.STATUS.get(f) == 'rtti_identified': rid.add(f)
    va, sl = V.primary(b)
    named = [j for j in sl if V.NAME.get(sl[j])]
    un = [j for j in sorted(sl) if not V.NAME.get(sl[j])]
    res.append((len(sc), len(rid), b, sc, na, len(sl), len(named), un[0] if un else '-', V.base0(b) or '-'))
res.sort(key=lambda x: (-x[0], -x[1], x[2]))
for n, r, b, sc, na, ns_, nn, fu, db in res:
    out.write(f'{b}\t{n}\t{",".join(sc)}\t{na}\t{r}\t{ns_}\t{nn}\t{fu}\t{db}\n')
out.close(); print(len(res))
