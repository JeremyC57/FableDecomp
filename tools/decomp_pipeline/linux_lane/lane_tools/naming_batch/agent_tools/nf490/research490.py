#!/usr/bin/env python3
"""research490.py (NF490 step 6, script-only, no edits): identity research for the access-only rows whose PDB candidate another address
already claims (ACCESS_TRIAGE / acc_n RESULTS "identity: ... claimed by"), the rows whose RTTI label names a different member, and the
rows whose only rtti-vtables slot belongs to another class (R486-3). Per address in {row} + claimers: self symbol (self_symbols.tsv),
catalog name (auto-re-candidates.tsv), RTTI label (labels_rtti_port.tsv), rtti-vtables placements (class@vtable:slot), retail length.
PDB side: every spelling of `?meth@scope@@` in Ego_r / FableWin / Ego_d carved (the overload set), and the candidate's presence.
Verdict (evidence-ranked, never applied): ROW_RIGHT / CLAIMER_RIGHT / BOTH_OVERLOADS / UNRESOLVED with the reason -> work/research.tsv."""
import csv, re, os, collections, sys
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__))) + '/'; R = '/home/user/FableDecomp/'
def tsv(p):
    return [l.rstrip('\n').split('\t') for l in open(p, encoding='utf-8', errors='replace')]
self_ = {f[0].lower(): f[1] for f in tsv(R + 'rebuild/oracles/self_symbols.tsv')[1:] if len(f) > 1}
cat = {}; clen = {}
for f in tsv(R + 'rebuild/oracles/auto-re-candidates.tsv')[1:]:
    if len(f) > 2: cat[f[0].lower()] = f[1]; clen[f[0].lower()] = f[2]
lab = {f[0].lower().replace('0x', ''): f[1] for f in tsv(R + 'ghidra_out/labels_rtti_port.tsv') if len(f) > 1}
slots = collections.defaultdict(list)
for f in tsv(R + 'rebuild/manifest/rtti-vtables.tsv')[1:]:
    if len(f) > 3: slots[f[3].lower()].append('%s@%s:%s' % (f[0], f[1], f[2]))
def names(fn, col=1):
    s = set()
    for f in tsv(R + 'ghidra_out/' + fn):
        if len(f) > col and f[col].startswith('?'): s.add(f[col])
    return s
egor, fwin = names('egor_pdb_names.tsv'), names('fablewin_pdb_names.tsv')
egod = set()
for f in tsv(R + 'ghidra_out/egod_carved_names.tsv'):
    for x in f:
        if x.startswith('?') and '@std@@' not in x: egod.add(x)
rb = {}
for f in tsv(R + 'ghidra_out/rtti_bases.tsv')[1:]:
    if len(f) > 4: rb[f[1]] = f[4]
SPLIT = re.compile(r'^(\?[^@?]+@((?:[^@]+@)*?)@)([A-Z])(.*)$')
def variants(g):
    m = SPLIT.match(g); p = m.group(1) if m else g
    out = {}
    for nm, st in (('egor', egor), ('fwin', fwin), ('egod', egod)):
        out[nm] = sorted(x for x in st if x.startswith(p))
    return out
def info(a):
    return 'self=%s | cat=%s | len=%s | label=%s | slots=%s' % (self_.get(a, '-'), cat.get(a, '-'), clen.get(a, '-'), lab.get(a, '-'), ';'.join(slots.get(a, [])[:4]) or '-')
res = [r for r in csv.DictReader(open(A + 'work/acc_n/RESULTS.tsv'), delimiter='\t')]
tri = {r['address']: r for r in csv.DictReader(open(A + 'input/ACCESS_TRIAGE.tsv'), delimiter='\t')}
out = ['kind\taddress\tpdb_candidate\tclaimers\tverdict\tevidence']
def classof(g):
    m = SPLIT.match(g); return '::'.join(reversed(m.group(2).rstrip('@').split('@'))) if m else ''
for r in res:
    a = r['address']; g = r['new']
    if r['reason'].startswith('identity:'):
        cl = re.findall(r'[0-9a-f]{8}', r['reason'].split('address', 1)[1])
        v = variants(g); nvar = {k: len(x) for k, x in v.items()}
        claim_self = [c for c in cl if self_.get(c) == g]; claim_lab = [c for c in cl if lab.get(c) == g]
        cls = classof(g); meth = re.match(r'\?([^@]+)@', g).group(1)
        own_slot_row = [s for s in slots.get(a, []) if s.split('@')[0] == cls]
        own_slot_cl = {c: [s for s in slots.get(c, []) if s.split('@')[0] == cls] for c in cl}
        why = []
        if claim_lab: verdict = 'CLAIMER_RIGHT'; why.append('RTTI label at %s is the candidate' % ','.join(claim_lab))
        elif lab.get(a) == g: verdict = 'ROW_RIGHT'; why.append('RTTI label at the row is the candidate')
        elif max(nvar['egor'], nvar['fwin']) >= 2 and len(cl) == 1:
            verdict = 'BOTH_OVERLOADS'; why.append('PDB has %d / %d spellings of %s (overload set): the row may be the other overload' % (nvar['egor'], nvar['fwin'], meth))
        elif own_slot_row and not any(own_slot_cl.values()): verdict = 'ROW_RIGHT'; why.append('only the row sits in a %s vftable slot' % cls)
        elif any(own_slot_cl.values()) and not own_slot_row: verdict = 'CLAIMER_RIGHT'; why.append('only the claimer sits in a %s vftable slot' % cls)
        else: verdict = 'UNRESOLVED'; why.append('no discriminating placement (claimer self %s)' % ('== candidate' if claim_self else '!= candidate'))
        ev = '; '.join(why) + ' || row: ' + info(a) + ' || ' + ' || '.join('%s: %s' % (c, info(c)) for c in cl) + ' || PDB egor=%s fwin=%s egod=%s' % (
            '|'.join(v['egor']) or '-', '|'.join(v['fwin']) or '-', '|'.join(v['egod']) or '-')
        out.append('\t'.join(['identity', a, g, ','.join(cl), verdict, ev]))
    elif r['reason'].startswith('RTTI label names a different member'):
        pass
# R488-3 wide-stage rows: a label naming a different member, and the other-class slot rows (R486-3)
ww = [x for x in csv.DictReader(open(A + 'work/acc_n/WIDE_WHY.tsv'), delimiter='\t')]
for x in ww:
    a, why = x['address'], x['wide_reason']
    g = tri.get(a, {}).get('pdb_candidate', '')
    if why.startswith('RTTI label names a different member'):
        out.append('\t'.join(['label_other', a, g, '', 'IDENTITY_RESEARCH', 'label %s v PDB candidate %s || row: %s' % (lab.get(a), g, info(a))]))
    elif 'slot classes' in why:
        cls = classof(g); sc = re.search(r'slot classes ([^)]*)', why).group(1).split(',')
        rel = []
        for c in sc:
            al = rb.get(c, '')
            rel.append('%s %s %s' % (c, 'derives from' if re.search(r'(^|;)%s@' % re.escape(cls), al) else 'does NOT derive from', cls))
        v = 'INHERITED_SLOT' if all('derives from' in x and 'NOT' not in x for x in rel) else 'SIBLING_CLASS'
        out.append('\t'.join(['other_class_slot', a, g, '', v, '; '.join(rel) + ' (R486-3: inherited -> R482-2 holds; siblings -> the name\'s class is in doubt) || row: ' + info(a)]))
open(A + 'work/research.tsv', 'w').write('\n'.join(out) + '\n')
c = collections.Counter((l.split('\t')[0], l.split('\t')[4]) for l in out[1:]); print(c)
# ---- part 2: object-neighbourhood evidence for the identity rows (Ego_r / FableWin per-object function lists). For the candidate name,
# the objects that define it; for each retail address (row + claimers), the objects of its landed neighbours (the 6 nearest landed self
# symbols on each side that a per-object list places): retail keeps each .obj slice contiguous, so the address whose neighbourhood is the
# candidate's object is the better identity. Verdict NEIGHBOUR_ROW / NEIGHBOUR_CLAIMER / NEIGHBOUR_BOTH / NEIGHBOUR_NONE.
import bisect
objof = collections.defaultdict(set)
for fn in ('egor_obj_functions.tsv', 'fablewin_obj_functions.tsv'):
    for f in tsv(R + 'ghidra_out/' + fn):
        if len(f) > 6 and f[6].startswith('?'): objof[f[6]].add(os.path.basename(f[0].replace('\\', '/')).lower())
addrs = sorted(int(a, 16) for a, s in self_.items() if s and s in objof)
def neigh(a, k=6):
    x = int(a, 16); i = bisect.bisect_left(addrs, x); c = collections.Counter()
    for j in list(range(max(0, i - k), i)) + list(range(i + (1 if i < len(addrs) and addrs[i] == x else 0), min(len(addrs), i + k + 1))):
        for o in objof[self_['%08x' % addrs[j]]]: c[o] += 1
    return c
out2 = ['address\tpdb_candidate\tcandidate_objects\trow_neighbour_objects\tclaimer_neighbour_objects\tneighbour_verdict\tfirst_verdict']
for l in out[1:]:
    f = l.split('\t')
    if f[0] != 'identity': continue
    a, g, cl = f[1], f[2], [c for c in f[3].split(',') if c]
    co = objof.get(g, set()); rn = neigh(a); cn = {c: neigh(c) for c in cl}
    rhit = sum(rn[o] for o in co); chit = {c: sum(n[o] for o in co) for c, n in cn.items()}
    best = max(chit.values()) if chit else 0
    v = 'NEIGHBOUR_NONE' if not co or (rhit == 0 and best == 0) else ('NEIGHBOUR_BOTH' if rhit and best else ('NEIGHBOUR_ROW' if rhit else 'NEIGHBOUR_CLAIMER:' + ','.join(c for c, h in chit.items() if h)))
    out2.append('\t'.join([a, g, ','.join(sorted(co)) or '-', ','.join('%s:%d' % kv for kv in rn.most_common(2)) or '-',
                           ' | '.join('%s=%s' % (c, ','.join('%s:%d' % kv for kv in n.most_common(2)) or '-') for c, n in cn.items()), v, f[4]]))
open(A + 'work/research_neigh.tsv', 'w').write('\n'.join(out2) + '\n')
print(collections.Counter(l.split('\t')[5].split(':')[0] for l in out2[1:]))
