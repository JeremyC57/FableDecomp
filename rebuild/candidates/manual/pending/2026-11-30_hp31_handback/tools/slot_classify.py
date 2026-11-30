#!/usr/bin/env python3
"""slot_classify.py <PAIRS.tsv> <rec.json> <outdir> [<hp25 SLOT_CANDIDATES.tsv>]: HP27 item 3. Reads the slot rows of a witness501s
derive (PAIRS.tsv, source == slot) and writes, per distinct (symbol, target) after the `??_E` -> `??_G` fold and the ?A0x merge:
  SLOT_SELF_SAME.tsv   missing pairs whose symbol equals the target's self (rec self_leaf, R507-4) after the fold: RHP26-1's bulk
                       channel, in apply_table format (action symbol target witness note) so `apply_table --dry` runs on it directly.
  SLOT_OTHER.tsv       every other missing pair, with a class:
                         placeholder   placeholder virtual of a local model (__purecall, ?vNN@ / ?sNN@ / _<hex> / Runtime stand-ins, or a
                                       slot symbol in no PDB set while the target's self is in one)
                         pdb_name      real PDB-name difference (the slot symbol is in a PDB set and the self is not: a respell candidate;
                                       or both are, different members, not an alias)
                         base_name     a base class's member at an override's address (same member, the slot's class is an RTTI base of
                                       the self's class)
                         alias         two PDB names at one retail body (the tracker reads the target split_pdb_multi / both spellings are
                                       PDB names of the same member in different classes that are not bases of each other)
                         unclassified  none of the above (no self, or neither spelling in a PDB set and no stand-in pattern)
  SELF_TARGET.tsv      slot pairs whose target is the emitting row itself, split by RHP26-2: skip (slot symbol == the row's own self,
                       exact; `fold` also listed) / emit (the row's vftable contradicts its self).
  HP25_B235.tsv        (with the 4th argument) HP25's (b) B_NAME_FIX pairs that are not alias, base_scope or PDB-name respells, classified
                       by the same rules against this rec dump.
  summary.txt          counts. Text only; no bytes."""
import sys, os, re, json, csv, collections
pairs_p, rec_p, od = sys.argv[1:4]; hp25 = sys.argv[4] if len(sys.argv) > 4 else None
os.makedirs(od, exist_ok=True)
R = os.environ.get('FABLE_ROOT', '/home/user/FableDecomp')
ANON = re.compile(r'\?A0x[0-9a-f]{8}@')
def norm(s): s = ANON.sub('?A0x@', s); return '??_G' + s[4:] if s.startswith('??_E') else s
rec = json.load(open(rec_p))
SRC = {}
def selfof(t):
    r = rec.get(t) or {}; s = r.get('self_leaf') or ''; SRC[t] = 'self_leaf' if s else '-'
    if not s and r.get('n_spellings') == 1 and r.get('names'): s = r['names'][0]; SRC[t] = 'one_spelling_fallback'
    return s, r.get('status', 'untracked')
PDB = set()
for f in ('egor_pdb_names.tsv', 'fablewin_pdb_names.tsv', 'egod_carved_names.tsv'):
    for l in open(os.path.join(R, 'ghidra_out', f), encoding='utf-8', errors='replace'):
        if l.startswith('#'): continue
        q = l.rstrip('\n').split('\t')
        for x in q[:2]:
            if x.startswith('?'): PDB.add(x)
def inpdb(s): return s in PDB or norm(s) in PDB or ('??_E' + s[4:] if s.startswith('??_G') else s) in PDB
BASES = {}
for l in open(os.path.join(R, 'ghidra_out', 'rtti_bases.tsv'), encoding='utf-8', errors='replace').read().splitlines()[1:]:
    q = l.split('\t')
    if len(q) >= 5: BASES[q[1]] = {b.split('@')[0] for b in q[4].split(';') if b}
def parse(s):
    """(member, class 'NS::C') of a mangled name, roughly (None for unparsed)."""
    s = ANON.sub('?A0x@', s)
    m = re.match(r'^\?\?(_G|_E|_7|0|1|_D)(.*?)@@', s)
    if m: mem, sc = '??' + ('_G' if m.group(1) == '_E' else m.group(1)), m.group(2)
    else:
        m = re.match(r'^\?([A-Za-z_][A-Za-z0-9_]*)@(.*?)@@', s)
        if not m: return None, None
        mem, sc = m.group(1), m.group(2)
    if '?$' in sc: return mem, None
    parts = [p for p in sc.split('@') if p]
    return mem, '::'.join(reversed(parts)) if parts else ''
PH = re.compile(r'^\?(v[0-9a-fA-F]{2}|s\d+|Slot\d+|Virtual\w*\d|vslot\d+|v\d+|VirtualSlot\w*|Unproven\w*|Placeholder\w*)@|Runtime@|_[0-9a-fA-F]{6,8}@|Methods@|_Retail@|Stub@')
def klass(s, t, st):
    self_, status = st
    if not self_: return 'unclassified', 'no_self (%s)' % status
    if s == '__purecall': return 'placeholder', 'purecall_local_model'
    sp, tp = inpdb(s), inpdb(self_)
    if PH.search(s) and not sp: return 'placeholder', 'stand_in_pattern'
    ms, cs = parse(s); mt, ct = parse(self_)
    if ms and mt and ms == mt and cs and ct and cs != ct:
        if cs in BASES.get(ct, ()): return 'base_name', 'base %s of %s' % (cs, ct)
        if sp and tp and ct not in BASES.get(cs, ()): return 'alias', 'same member, unrelated classes, both PDB'
    if sp and tp and status == 'split_pdb_multi': return 'alias', 'split_pdb_multi'
    if sp and not tp: return 'pdb_name', 'slot symbol in a PDB set, self not (respell candidate)'
    if sp and tp: return 'pdb_name', 'both PDB, different (%s)' % ('same member' if ms == mt else 'other member')
    if tp and not sp: return 'placeholder', 'local-model spelling, self proven'
    if PH.search(self_): return 'unclassified', 'self is a stand-in, slot symbol not PDB'
    return 'unclassified', 'neither spelling in a PDB set'
rows = list(csv.DictReader(open(pairs_p), delimiter='\t'))
import glob
LEAFADD = set()
for f in glob.glob(os.path.join(os.path.dirname(pairs_p), 'HAND_TABLE_CHANGES_*.tsv')):
    for l in open(f).read().splitlines()[1:]:
        q = l.split('\t'); LEAFADD.add((norm(q[1]), q[2]))
H25 = set()
if hp25:
    for x in csv.DictReader(open(hp25), delimiter='\t'): H25.add((x['symbol'], x['target']))
slot = [r for r in rows if r['source'] == 'slot']
c = collections.Counter(); same = {}; other = {}; selft = {}
for r in slot:
    s, t, a, w = r['symbol'], r['target'], r['witness'], r['table']
    c['slot_rows'] += 1; c['table_' + w] += 1
    if w == 'self_target':
        own = selfof(a)[0]; k = (s, t)
        if k not in selft: selft[k] = (a, r['vftable_slot'], own, 'skip' if s == own else 'emit', 'y' if norm(s) == norm(own) else 'n')
        continue
    if w != 'missing': continue
    k = (norm(s), t); st = selfof(t)
    if st[0] and norm(s) == norm(st[0]):
        same.setdefault(k, (s, t, a, r['vftable_slot'], st[1]))
    else:
        if k not in other: other[k] = (s, t, a, r['vftable_slot'], st[1], st[0]) + klass(s, t, st)
with open(od + '/SLOT_SELF_SAME.tsv', 'w') as o:
    o.write('action\tsymbol\ttarget\twitness\tnote\n')
    for k, (s, t, a, vs, ts) in sorted(same.items(), key=lambda kv: (kv[1][1], kv[1][0])):
        c['self_same_src_' + SRC.get(t, '-')] += 1
        if k in LEAFADD: c['self_same_also_leaf_add'] += 1
        o.write('add\t%s\t%s\t%s\tHP27 slot witness (RHP26-1 bulk): %s emitted by landed row %s; symbol = target self after the ??_E fold (target %s)\n' % (s, t, a, vs, a, ts))
cc = collections.Counter(); ccd = collections.Counter()
with open(od + '/SLOT_OTHER.tsv', 'w') as o:
    o.write('symbol\ttarget\twitness\tvftable_slot\ttarget_status\ttarget_self\tclass\tdetail\n')
    for k, v in sorted(other.items(), key=lambda kv: (kv[1][1], kv[1][0])):
        o.write('\t'.join(v) + '\n'); cc[v[6]] += 1; c['other_also_leaf_add'] += k in LEAFADD; ccd[(v[6], v[7].split(' (')[0] if v[6] != 'base_name' else 'base')] += 1
st_c = collections.Counter()
with open(od + '/SELF_TARGET.tsv', 'w') as o:
    o.write('symbol\ttarget\tvftable_slot\trow_self\trhp26_2\tfold_equal\thp25_54\n')
    for (s, t), (a, vs, own, d, f) in sorted(selft.items(), key=lambda kv: kv[0][1]):
        h = 'y' if (s, t) in H25 else 'n'
        o.write('\t'.join((s, t, vs, own, d, f, h)) + '\n'); st_c[(d, f)] += 1; st_c['hp25_54_' + h] += 1
b235 = collections.Counter()
if hp25:
    with open(od + '/HP25_B235.tsv', 'w') as o:
        o.write('symbol\ttarget\tvftable\tslot\thp25_kind\tsymbol_in_pdb\tself_in_pdb\ttarget_status_now\ttarget_self_now\tclass\tdetail\n')
        for x in csv.DictReader(open(hp25), delimiter='\t'):
            if x['group'] != 'B_NAME_FIX' or x['kind'] in ('dtor_alias', 'base_scope') or (x['symbol_in_pdb'] == 'y' and x['self_in_pdb'] == 'n'): continue
            st = selfof(x['target'])
            if st[0] and norm(x['symbol']) == norm(st[0]): k2 = ('self_same_now', 'the target self was respelled since HP25')
            else: k2 = klass(x['symbol'], x['target'], st)
            o.write('\t'.join((x['symbol'], x['target'], x['vftable'], x['slot'], x['kind'], x['symbol_in_pdb'], x['self_in_pdb'], st[1], st[0][:160]) + k2) + '\n')
            b235[k2[0]] += 1
with open(od + '/summary.txt', 'w') as o:
    o.write('slot PAIRS rows %d; by table %s\n' % (c['slot_rows'], {k: v for k, v in c.items() if k.startswith('table_')}))
    o.write('SLOT_SELF_SAME distinct (folded) pairs: %d (self from rec self_leaf %d, from the one-spelling fallback %d; also a leaf add %d)\n' % (len(same), c['self_same_src_self_leaf'], c['self_same_src_one_spelling_fallback'], c['self_same_also_leaf_add']))
    o.write('SLOT_OTHER also a leaf add: %d (derive excludes these from its slot add lines)\n' % c['other_also_leaf_add'])
    o.write('SLOT_OTHER distinct pairs: %d by class %s\n' % (len(other), dict(cc)))
    for k, v in sorted(ccd.items(), key=lambda kv: -kv[1]): o.write('  %s\t%d\n' % (k, v))
    o.write('SELF_TARGET distinct pairs: %d by (RHP26-2, fold_equal) %s\n' % (len(selft), dict(st_c)))
    if hp25: o.write('HP25 (b) residual pairs: %d by class %s\n' % (sum(b235.values()), dict(b235)))
print(open(od + '/summary.txt').read())
