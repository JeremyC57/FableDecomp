#!/usr/bin/env python3
"""so_cands.py : GEN4 step 1a, self-only collision rename candidates (owner 2026-12-21 "Allow, link-fix only"; FZ2 PLAN section 5).
A row qualifies when, at HEAD (census index so/cidx.pkl, tracker rec.json):
  - link-first group 1, tracker status split_unknown (never split_fixable / pdb / rtti: evidence fixes those names);
  - its self L is the self of at least one other row (a shared catalog label: the collision);
  - every binder spelling X != L of the address is undefined everywhere (no row self is X), every census binding of X goes to this
    address alone (one target after the rename), and FZ2's binder probe saw only references (bucket U, no emitted copy);
  - every differing binder declares X row-locally (FZ2 decl=local: not header-made);
  - neither L nor any X is in a PDB name set (egor / fablewin / egod) nor the symbol map name at the address.
  - no binder spells L at this address (it would be stranded on the other definers of L);
  - GEN4 evidence routing (advisor 2026-12-21): a symbol map name at the address in either map (7eefa5473e / d1bddab846), a PDB-set
    proposal, a tracker PDB / RTTI name, a PDB or header class token or a free real-name match (gen1 candidates.py REALCLS / realname)
    on L or any X, or an X that is a template / std instance (the caller fixes T): the row goes to so/SO_AGENT.tsv, never generated;
    a special-member self (??0 / ??1 / operator) is held (class-rename path off).
Writes so/SO_CANDS.tsv, so/CANDIDATES_SO.tsv (gen1 CANDIDATES.tsv columns, lane SO, for the step 1 chain and gen_kit2),
so/SO_AGENT.tsv (address, reason, evidence) and so/SO_REJECT.tsv (first failing reason)."""
import os, re, json, pickle, collections, csv
S = os.environ['S']; W = os.environ.get('W', S + '/wt_gen1'); G = S + '/gen4'
ent, rec, rev, stale = pickle.load(open(G + '/so/cidx.pkl', 'rb'))
trk = json.load(open(G + '/rec.json'))
LF = W + '/rebuild/candidates/manual/naming/link_first'
grp = {}
for i in (1, 2, 3):
    for l in open('%s/LINK_BREAKING_OPEN.part%d.tsv' % (LF, i)):
        q = l.rstrip('\n').split('\t')
        if re.fullmatch(r'[0-9a-f]{8}', q[0]): grp[q[0]] = q[3]
tg = {x['addr']: x for x in json.load(open(S + '/fz2/work/targets.json'))}
pdb = set()
for fn in ('egor_pdb_names.tsv', 'fablewin_pdb_names.tsv', 'egod_carved_names.tsv'):
    for l in open(W + '/ghidra_out/' + fn, errors='replace'):
        q = l.rstrip('\n').split('\t')
        for x in q[1:]:
            if x.startswith('?') or x.startswith('_'): pdb.add(x)
selfs = collections.defaultdict(set)
for a, r in rec.items():
    if r['self']: selfs[r['self']].add(a)
btarg = collections.defaultdict(set)
for t, l in rev.items():
    for b, s in l: btarg[s].add(t)
import sys; sys.path.insert(0, S + '/gen1/tools'); from shapes import demangle_parts
I = pickle.load(open(G + '/idx_new/idx.pkl', 'rb'))
REALCLS = set(I['hdrs'])
for k_ in ('egor', 'fablewin', 'egod'):
    for s_ in I['pdb'][k_]:
        for m_ in re.finditer(r'@([A-Z]\w+)@@', s_): REALCLS.add(m_.group(1))
for l_ in open(W + '/ghidra_out/struct_layouts_egor.tsv', errors='replace'):
    if l_.startswith('@STRUCT\t'): REALCLS.add(l_.split('\t')[1])
pdball = I['pdb']['egor'] | I['pdb']['fablewin'] | I['pdb']['egod']
proven_at = collections.defaultdict(list)
for t_, r_ in trk.items():
    if r_.get('status') == 'agree_pdb' and r_.get('pdb_spelling'): proven_at[r_['pdb_spelling']].append(t_)
byid = collections.defaultdict(set)
for n_ in pdball:
    m_ = re.match(r'\?([A-Za-z_]\w*)@([A-Za-z_]\w*@)*@', n_) or re.match(r'[_@]([A-Za-z_]\w*?)(?:@\d+)?$', n_)
    if m_: byid[m_.group(1)].add(n_)
def realname(sym):
    k_, id_, cls_ = demangle_parts(sym)
    if cls_ and cls_ in REALCLS: return 'class token ' + cls_
    for c_ in re.findall(r'(?:@|\?\?[0-9A-Z_])([A-Z][A-Za-z0-9_]+)@@', sym):
        if c_ in REALCLS and c_ not in ('T', 'S'): return 'class token ' + c_
    if id_ and not cls_ and (k_.startswith('c_') or k_.startswith('free')):
        cands_ = set(byid.get(id_, ()))
        parts = id_.split('_')
        for i_ in range(1, len(parts)):
            c_, m_ = '_'.join(parts[:i_]), '_'.join(parts[i_:]).strip('_')
            if m_: cands_ |= {n for n in byid.get(m_, ()) if ('@' + c_ + '@') in n}
        free = sorted(n for n in cands_ if not proven_at.get(n))
        if free: return 'real name possible ' + free[0][:70]
    return ''
EV = {}
for tag, fn in (('7eef', 'EVIDENCE_OLDMAP.tsv'), ('d1bd', 'EVIDENCE_NEWMAP.tsv')):
    for r_ in csv.DictReader(open(G + '/' + fn), delimiter='\t', quoting=csv.QUOTE_NONE): EV.setdefault(r_['address'], {})[tag] = r_
agent = []
# main 2026-12-21: PB1 hands back rows for the cheaper edit (caller spelling a made-up list_T_ class, a one-argument vector<T> caller
# model, or a plain uninitialized_fill_n): their template caller spelling is not evidence here, so the template routing is skipped
PB1BACK = set(); PB1NOTE = {}
_pf = S + '/p9_pb1/g4/TO_GEN4.tsv'
if os.path.exists(_pf):
    PB1BACK = {l.split('\t')[0] for l in open(_pf).read().splitlines()[1:] if l.strip()}
def A(a, why, ev=''): agent.append((a, why, ev))
out, rej = [], []
def R(a, why): rej.append((a, why))
for a, g in sorted(grp.items()):
    if not g.startswith('1'): continue
    st = (trk.get(a) or {}).get('status')
    if st != 'split_unknown': continue   # landed generated rows are generated_linkonly / agree_* and drop out here
    r = rec.get(a)
    if not r: R(a, 'no census'); continue
    L = r['self']
    if len(selfs[L] - {a}) == 0: R(a, 'self not shared'); continue
    if L in pdb: R(a, 'self in a PDB name set'); continue
    bs = rev.get(a, []); X = sorted({s for b, s in bs if s != L})
    if not X: R(a, 'no differing binder spelling'); continue
    bad = [s for s in X if selfs.get(s)]
    if bad: R(a, 'X defined as a row self: ' + bad[0]); continue
    bad = [s for s in X if btarg[s] != {a}]
    if bad: R(a, 'X bound to several targets: ' + bad[0]); continue
    bad = [s for s in X if s in pdb]
    if bad: R(a, 'X in a PDB name set: ' + bad[0]); continue
    t = tg.get(a)
    if not t or 'skip' in t: R(a, 'no FZ2 binder probe'); continue
    if t.get('bucket') != 'U': R(a, 'FZ2 bucket ' + str(t.get('bucket'))); continue
    diff = [e for e in t['b'] if not e['same']]
    if {e['sym'] for e in diff} != set(X): R(a, 'binder spellings changed since refresh 37'); continue
    if any(e.get('decl') != 'local' for e in diff): R(a, 'X header-made (decl %s)' % ','.join(sorted({e.get('decl', '?') for e in diff}))); continue
    same = sorted({b for b, s in bs if s == L})
    if same: R(a, 'a binder spells L at this address: ' + same[0]); continue
    ev = EV.get(a, {})
    if not ev: R(a, 'no evidence row'); continue
    w = []
    for tag, e in sorted(ev.items()):
        mp = e['map'].split('|')
        if len(mp) > 1 and mp[1] not in ('OPEN', ''): w.append('map %s %s' % (tag, e['map'][:90]))
        if e['proposed_pdb_sets']: w.append('pdb-set proposal %s' % e['proposed'][:80])
        if e['trk_pdb'] or e['trk_rtti']: w.append('tracker pdb/rtti %s %s' % (e['trk_pdb'][:60], e['trk_rtti'][:60]))
    tx = [x for x in X if '?$' in x or '@std@@' in x]
    if tx and a not in PB1BACK: w.append('caller spelling is a template / std instance (caller fixes T): ' + tx[0][:100])
    for s in ([L] if a in PB1BACK else [L] + X):
        rn = realname(s)
        if rn: w.append('%s on %s' % (rn, s[:80]))
    if a in PB1BACK: PB1NOTE[a] = ' | '.join(w) if w else '-'
    if w and a in PB1BACK: w = []   # main 2026-12-21: PB1 reviewed this evidence and rejected it (the rejected proposal goes in the note, ROW_NOTES)
    if w: A(a, w[0].split(' ')[0] + ' ' + w[0].split(' ')[1], ' | '.join(w)); continue
    if any(re.match(h_, L) for h_ in (r'^@ilog2?@4$', r'^\?erase@CRetailVector_pod8@@', r'^\?\?1CRetailTree_erase[0-9a-f]{8}@@QAE@XZ$')): R(a, 'HELD main hold family (gen1 MAIN_HOLD)'); continue
    if L.startswith('??') or demangle_parts(L)[0] in ('ctor', 'dtor', 'op'): R(a, 'HELD special-member self (class-rename path off)'); continue
    out.append((a, L, len(selfs[L]), ';'.join(X), ';'.join(sorted({b for b, s in bs if s != L})), ';'.join(same), r['src']))
with open(G + '/so/SO_CANDS.tsv', 'w') as f:
    f.write('address\tself\tn_definers\tcaller_spellings\tcallers\tsame_binders\tsource\n')
    for o in out: f.write('\t'.join(map(str, o)) + '\n')
_why = {l.split('\t')[0]: l.split('\t')[2] for l in open(_pf).read().splitlines()[1:] if l.strip()} if PB1BACK else {}
with open(G + '/so/PB1_NOTES.tsv', 'w') as f:
    for a_, e_ in sorted(PB1NOTE.items()):
        f.write('%s\tRejected name evidence (PB1 review 2026-12-21, cheaper edit; owner "Yes to both"): %s. Evidence seen: %s.\n' % (a_, _why.get(a_, '').rstrip('.'), e_[:300]))
with open(G + '/so/SO_AGENT.tsv', 'w') as f:
    f.write('address\treason\tevidence\n')
    for o in agent: f.write('\t'.join(o) + '\n')
keys = ['address', 'lane', 'self', 'grade', 'size', 'refs', 'vft_slots', 'tables_no_rtti', 'table_class_by_store', 'n_exact_binders', 'binder_spellings',
        'proposed', 'src_form', 'twins', 'neighbours']
with open(G + '/so/CANDIDATES_SO.tsv', 'w') as f:
    f.write('\t'.join(keys) + '\n')
    for o in out:
        e = dict(EV[o[0]]['d1bd']); e['lane'] = 'SO'
        f.write('\t'.join(str(e[k]) for k in keys) + '\n')
print('agent', len(agent), collections.Counter(x[1] for x in agent).most_common())
with open(G + '/so/SO_REJECT.tsv', 'w') as f:
    for o in rej: f.write('\t'.join(o) + '\n')
print('candidates', len(out)); print(collections.Counter(w.split(':')[0] for a, w in rej).most_common())
