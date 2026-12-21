#!/usr/bin/env python3
"""map_names.py: tier A list from the symbol map (owner 2026-12-21, EXTRA_RULES "the symbol map outranks the old catalog labels").
Every open address (EVIDENCE_ALL.tsv) whose map tier is P1-P3 (P1a / P2a included): address, map name, tier, in-PDB-set, and why a tool
may not apply it (twin, Dinkumware spelling, ownership / band, same as self). Writes $GEN/MAP_NAMES.tsv."""
import os, re, csv, glob, pickle, collections
S = os.environ['S']; G = os.environ.get('GEN', S + '/gen1'); W = os.environ.get('W', S + '/wt_gen1')
I = pickle.load(open(G + '/idx/idx.pkl', 'rb')); pdb = I['pdb']
DINKUM = re.compile(r'_Vector_val|_List_val|_Uninit_def|_unchecked|_Vector_iterator|_Vector_const_iterator|_Tree_val|_Insert@|_Find@|_Tidy@|_Uninit_copy|_Uninit_fill|_Destroy_range|_Ufill|_Umove|_Ucopy|_Buynode|_Freenode|_Nodeptr|_Myhead|_Tree_nod|_List_nod|_Ptrit|_Container_base|_Lockit|_Mylast|_Myfirst|_Myend|_Tmap_traits|_Tset_traits|_Tree@')
HX = re.compile(r'\b([0-9a-f]{8})\b')
def addrs(p):
    s = set()
    for l in open(p, errors='replace'):
        if not l.startswith('#'): s |= set(m.group(1) for m in HX.finditer(l.lower()))
    return s
LF = W + '/rebuild/candidates/manual/naming/link_first'
own = {'B_LIST': set(l.split('\t')[0].lower() for l in open(LF + '/agents/B/B_LIST.tsv').read().splitlines()[1:] if l), 'hp_samples': addrs(S + '/hp_samples/active.txt')}
for f in glob.glob(S + '/p7_inflight/*.txt'):
    if not f.endswith('GEN1.txt'): own['inflight:' + os.path.basename(f)] = addrs(f)
# main 2026-12-21: the fixed map (out_d1bddab846) gives the name; an old-map-only name (out_7eefa5473e) only when its sources include
# something other than cdx / cdxr / twin propagation (tiers P1a / P2a), and never for a twin
R = list(csv.DictReader(open(G + '/EVIDENCE_NEWMAP.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE))
OLD = {r['address']: r for r in csv.DictReader(open(G + '/EVIDENCE_OLDMAP.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE)}
out = []; c = collections.Counter()
PT = ('P1', 'P2', 'P3', 'P1a', 'P2a')
for r in R:
    a = r['address']; m = r['map'].split('|'); src = 'new'
    if len(m) < 3 or m[1] not in PT:
        mo = OLD.get(a, {}).get('map', '').split('|')
        if len(mo) < 3 or mo[1] not in ('P1', 'P2', 'P3') or not (set(mo[2].split(',')) - {'cdx', 'cdxr', 'trk'}): continue
        m = mo; src = 'old_only'
    name, tier = m[0], m[1]
    c['source:' + src] += 1
    sets = [k for k in ('egor', 'fablewin', 'egod') if name in pdb[k]]
    block = []
    if r['twins']: block.append('twin:' + r['twins'].split(';')[0])
    if tier in ('P1a', 'P2a'): block.append('twin_propagation_tier')
    if DINKUM.search(name): block.append('dinkumware_spelling')
    if 'CONFLICT' in r['map']: block.append('map_conflict')
    if name == r['self']: block.append('already_self')
    if 0x00900000 <= int(a, 16) <= 0x00BFFFFF: block.append('B_band')
    block += [k for k, s in own.items() if a in s]
    if a in I['stale']: block.append('stale_census_row')
    tool = 'yes' if not block else 'no'
    c['all'] += 1; c['tool_ok:' + tool] += 1; c['pdb_set:' + ('yes' if sets else 'no') + ':' + tool] += 1
    for b in block: c['block:' + b.split(':')[0]] += 1
    out.append((a, name, tier + ('' if src == 'new' else '(old map only: %s)' % m[2]), '+'.join(sets) or 'no', r['self'], r['recipe'], r['fix_kind'].split(' (')[0], tool, ';'.join(block)))
with open(G + '/MAP_NAMES.tsv', 'w') as f:
    f.write('address\tmap_name\ttier\tin_pdb_set\tcurrent_self\trp1_recipe\tfix_kind\ttool_ok\tblocked_by\n')
    for x in out: f.write('\t'.join(x) + '\n')
for k in sorted(c): print(c[k], k, sep='\t')
