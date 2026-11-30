#!/usr/bin/env python3
"""slotq520.py <rec.json> <out.tsv>: NF523 item 2 triage of HP25 SLOT_NAME_FIXES.tsv same_scope / symbol_in_pdb y / self_in_pdb n pairs.
Per pair: the fresh self (rec dump, R507-4), PDB sets of the slot symbol, the distinct slot symbols HP25's SLOT_CANDIDATES.tsv gives at the
target (folding rule), RHP7-10 (one slot index in every vftable holding the target, all classes), T3 columns 2/3, HOLDS, locks, HP26 rows,
and a mangled-name diff bucket. Reads only."""
import sys, csv, json, re, os, collections
R = '/home/user/FableDecomp'; P = R + '/rebuild/candidates/manual/pending/2026-11-30_hp25_handback'
S = os.environ['S']
rec = json.load(open(sys.argv[1])); out = sys.argv[2]
rows = list(csv.DictReader(open(P + '/SLOT_NAME_FIXES.tsv'), delimiter='\t'))
sel = [r for r in rows if r['kind'] == 'same_scope' and r['symbol_in_pdb'] == 'y' and r['self_in_pdb'] == 'n']
cand = list(csv.DictReader(open(P + '/evidence/i3/SLOT_CANDIDATES.tsv'), delimiter='\t'))
bytgt = collections.defaultdict(set)
for c in cand: bytgt[c['target']].add(c['symbol'])
eg = set(l.split('\t')[1].strip() for l in open(R + '/ghidra_out/egor_pdb_names.tsv', encoding='utf-8', errors='replace') if '\t' in l)
fw = set(l.split('\t')[1].strip() for l in open(R + '/ghidra_out/fablewin_pdb_names.tsv', encoding='utf-8', errors='replace') if '\t' in l)
ed = set()
for l in open(R + '/ghidra_out/egod_carved_names.tsv', encoding='utf-8', errors='replace'):
    for t in l.rstrip('\n').split('\t'):
        if t.startswith('?'): ed.add(t)
vt = collections.defaultdict(set)
for l in list(csv.DictReader(open(R + '/rebuild/manifest/rtti-vtables-full.tsv'), delimiter='\t')):
    vt[l['func_va']].add((l['class'], l['slot'], l['vtable_va']))
t3 = [l.rstrip('\n').split('\t') for l in open(R + '/rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv', encoding='utf-8')][1:]
holds = open(R + '/rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv', encoding='utf-8').read().lower()
claims = [l for l in open(R + '/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv', encoding='utf-8') if '\tclaimed\t' in l and 'NF530' not in l]
HP26 = {'00643de5','00644660','0064e83f','00442d50','00442e60','00443840','00443930','004446e0','004448a0','0064d3da','006542a4'}
def bucket(sym, self):
    m1 = re.match(r'^\?(\w+)@(.*?)@@([A-Z])([A-Z])(.*)$', sym); m2 = re.match(r'^\?(\w+)@(.*?)@@([A-Z])([A-Z])(.*)$', self)
    if not m1 or not m2: return 'c_unparsed'
    if m1.group(1, 2) != m2.group(1, 2): return 'c_scope'
    a1, c1, t1 = m1.group(3, 4, 5); a2, c2, t2 = m2.group(3, 4, 5)
    if t1 == t2 and c1 == c2: return 'a_letter_only'
    if t1 == t2: return 'b_letter_const'
    if c1 != c2 and (c1 == 'I' or c2 == 'I'): return 'c_convention'
    if 'CRetail' in t2 or '@2@' in t2 or 'U?$' in t2 or 'UC' in t2: return 'c_standin_type'
    if t1.replace('AAV', 'PAV').replace('ABV', 'PBV') == t2: return 'b_ptr_to_ref'
    if re.sub(r'[HIJK_N]', '#', t1.replace('_N', 'D')) == re.sub(r'[HIJK_N]', '#', t2.replace('_N', 'D')): return 'b_int_width'
    return 'c_signature'
with open(out, 'w') as f:
    f.write('n\tsymbol\ttarget\twitness\tself_hp25\tself_now\tstatus_now\tpdb_sets\tslot_syms_at_target\trtti_slots\tbucket\tblock\n')
    for i, r in enumerate(sel, 1):
        t = r['target']; x = rec.get(t, {}); self = x.get('self_leaf', '') or ''
        sets = ','.join(n for n, s in (('egor', eg), ('fablewin', fw), ('egod', ed)) if r['symbol'] in s)
        syms = sorted(bytgt.get(t, ()))
        slots = sorted(vt.get(t, ())); idx = {s[1] for s in slots}; cls = {s[0] for s in slots}
        blk = []
        if t in HP26 or r['witness'] in HP26: blk.append('HP26')
        T = '0x' + t.upper()
        for q in t3:
            if len(q) > 2 and (T.lower() in q[1].lower() or T.lower() in q[2].lower()): blk.append('T3:' + q[0])
        if t in holds or T.lower() in holds: blk.append('HOLDS')
        lk = S + '/w22/nflocks/' + t + '/owner'
        if os.path.exists(lk):
            o = open(lk).read().strip()
            if o not in ('released', 'NF530'): blk.append('LOCK:' + o)
        for c in claims:
            if t in c.lower() or T.lower() in c.lower(): blk.append('CLAIM'); break
        if len({re.sub(r'^\?\w+@', '', s).split('@@')[0] for s in syms}) > 1: blk.append('FOLD:' + '|'.join(syms))
        if len(idx) > 1: blk.append('SLOTIDX:' + ','.join(sorted(idx)))
        if self != r['target_self']: blk.append('SELF_MOVED')
        if self in eg or self in fw: blk.append('SELF_IS_PDB')
        f.write('\t'.join([str(i), r['symbol'], t, r['witness'], r['target_self'], self, x.get('status', ''), sets, '|'.join(syms),
                           ';'.join(f'{a}/{b}@{c}' for a, b, c in slots), bucket(r['symbol'], self), ' '.join(blk) or '-']) + '\n')
print(len(sel))
