#!/usr/bin/env python3
"""thin_tier.py : class of every PID row for the THIN-HOME form (probe3.jsonl) + what the generator (tier2.tsv) says for the same row.
verdict (first failing check): done (S) / hand:X_is_other_self / hand:old_self_binders / hand:wrong_direction / hand:third_multitarget /
 thin_fail:<status> (X not emitted, differs, compile) / thin_fail:not_pickany / thin_fail:inherits_strong (the binder's unit defines other
 strong functions: the --hthin proof refuses) / thin_fail:home_included or parent_has_includer (the --hthin proof refuses) /
 hand:vftable_madeup (unit defines a vftable under a made-up class) / hand:callee (a callee outside the pool gains a spelling) /
 thin_ready (name class AB), thin_madeup (AB, made-up scope: Q2), thin_alias (C: Q1), thin_standin (D: Q1)."""
import sys, os, re, csv, json, collections, pickle
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; A = S + '/auto1/'
sys.path.insert(0, A + 'tools')
def tsv(p): return {r['address']: r for r in csv.DictReader(open(p), delimiter='\t')}
T2 = tsv(A + 'work/tier2.tsv'); D = tsv(A + 'work/direction.tsv'); XC = tsv(A + 'work/xclass.tsv')
if os.path.exists(A + 'work/xclass_thin.tsv'): XC.update(tsv(A + 'work/xclass_thin.tsv'))   # xclass_thin.py: rows with no generated source, classified against the binder's text
BASE = json.load(open(A + 'work/base_r40.json'))
import pickle as _pk
REV = _pk.load(open('/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/auto1/work/idx_r40b.pkl', 'rb'))[2]   # census reverse index: target -> [(binder, spelling)]
def spell(t):
    r = BASE.get(t); out = {}
    if r is None: return None
    for part in (r.get('spellings') or '').split(' || '):
        m = re.match(r'(\S+) \((.*)\)$', part)
        if m: out[m.group(1)] = set(x.strip() for x in m.group(2).split(','))
    if r.get('self_leaf'): out.setdefault(r['self_leaf'], set()).add('self')
    return out
def grows(owner, new, t):
    """does respelling owner's reference to t as `new` give t one more spelling? Not when t already carries it. Otherwise it does, unless a
    spelling of t is bound by this owner ALONE in the census (that one leaves as the new one arrives: LF22_LIST_1's HAND lines, gate-passed).
    The tracker dump lists only the table witness per spelling, so the census reverse index decides who else binds it (P1's 0086d5e0:
    the witness of ??4SVector_006741e0 was the owner, but 0x0086d5a0 binds it too -> 006741e0 gained a spelling, gate step 8)."""
    sp = spell(t) if t else None
    if sp is None or new in sp: return False
    mine = set(s for b, s in REV.get(t, []) if b == owner); others = set(s for b, s in REV.get(t, []) if b != owner)
    selfs = (BASE.get(t) or {}).get('self_leaf')
    return not any(s not in others and s != selfs for s in mine)
# includers at HEAD: row -> rows whose source is a thin include of it
ipk = A + 'work/includers_r40.pkl'
if os.path.exists(ipk): hinc = pickle.load(open(ipk, 'rb'))
else:
    ix = pickle.load(open(A + 'work/idx_r40b.pkl', 'rb')); ent = ix[0]; R = '/home/user/FableDecomp/rebuild/src/compiled/'
    bysrc = {kv['Source'].split('/')[-1].lower(): a for a, kv in ent.items()}; hinc = collections.defaultdict(list)
    INC = re.compile(r'#\s*include\s*"([^"]*src/compiled/[^"]*\.cpp)"')
    for a, kv in ent.items():
        try: s0 = open(R + kv['Source'], encoding='utf-8', errors='replace').read()
        except OSError: continue
        for i in INC.findall(s0):
            p = bysrc.get(i.split('/')[-1].lower())
            if p and p != a: hinc[p].append(a)
    hinc = dict(hinc); pickle.dump(hinc, open(ipk, 'wb'))
# definer screen (probe3.py run with definers on the thin candidates) and strong-data check (probe3b.py), when present
DEFS = {}; SDATA = {}
if os.path.exists(A + 'work/probe3_def.jsonl'):
    for l in open(A + 'work/probe3_def.jsonl'):
        r_ = json.loads(l)
        if r_.get('definers') is not None: DEFS[r_['T']] = r_['definers']
if os.path.exists(A + 'work/probe3b.jsonl'):
    for l in open(A + 'work/probe3b.jsonl'):
        r_ = json.loads(l); SDATA[r_['T']] = r_.get('n_strong_data')
CDIFF = {}   # probe3c.py: callee names the HEAD home's leaf and the binder's copy spell differently (the stock --hthin proof fails on any)
if os.path.exists(A + 'work/probe3c.jsonl'):
    for l in open(A + 'work/probe3c.jsonl'):
        r_ = json.loads(l); CDIFF[r_['T']] = None if r_.get('err') else (r_.get('n_diff', 0) + r_.get('n_missing', 0))
rows = {}
for l in open(A + 'work/probe3.jsonl'):
    r = json.loads(l); a = r['T']; nc = r.get('nclass'); d = D.get(a, {}).get('verdict', ''); st = r.get('status')
    madeup_vft = [s for s in r.get('vft', []) if re.search(r'_[0-9a-fA-F]{8}@', s)]
    grow = [c for c in r.get('callees', []) if c['st'] == 'new' and grows(a, c['sym'], c['t'])]
    xmad = bool(re.search(r'@N[0-9a-fA-F]{8}@', r['X'])) or XC.get(a, {}).get('xclass') == 'madeup'
    if nc == 'S': v = 'done'
    elif nc == 'X2': v = 'hand:X_is_other_self'
    elif nc == 'O': v = 'hand:old_self_binders'
    elif d.startswith('BAD') or d == 'both_pdb': v = 'hand:wrong_direction'
    elif nc == 'C_multi': v = 'hand:third_multitarget'
    elif st not in ('MATCH', 'RELOCATION_MATCH'): v = 'thin_fail:' + str(st)
    elif r.get('sel') != 2: v = 'thin_fail:not_pickany'
    elif r.get('n_strong'): v = 'thin_fail:inherits_strong'
    elif a in hinc: v = 'thin_fail:home_included'
    elif r['B'] in hinc: v = 'thin_fail:parent_has_includer'
    elif SDATA.get(a): v = 'thin_fail:inherits_strong_data'
    elif madeup_vft: v = 'hand:vftable_madeup'
    elif any(d['v'] == 'STRONG' or (d['v'] == 'DIFF' and d.get('ref')) for d in DEFS.get(a, [])): v = 'hand:differing_definer'
    elif grow: v = 'hand:callee'
    else:
        v = {'C': 'thin_alias', 'D': 'thin_standin'}.get(nc, 'thin_madeup' if xmad else 'thin_ready')
        if CDIFF.get(a): v += '_f6'      # needs tool change F6: --hthin must take callee HAND pairs into its leaf map (P3: 14 of 32 homes)
        elif a in CDIFF and CDIFF[a] is None: v += '_f6'   # HEAD leaf not readable: unknown, counted with the rows that need the pairs
    rows[a] = dict(address=a, B=r['B'], nclass=nc, thin=v, tinst=T2.get(a, {}).get('verdict', 'tinst_fail'), vft=len(r.get('vft', [])), flagsdiff=r.get('flagsdiff'), screened=('def' if a in DEFS else '') + ('+data' if a in SDATA else ''))
w = open(A + 'work/thin_tier.tsv', 'w'); w.write('address\tbinder\tnclass\tthin\ttinst\tvft\tflagsdiff\tscreened\n')
for a in sorted(rows): r = rows[a]; w.write('\t'.join(str(r[k]) for k in ('address', 'B', 'nclass', 'thin', 'tinst', 'vft', 'flagsdiff', 'screened')) + '\n')
c = collections.Counter(r['thin'] for r in rows.values())
for k, n in sorted(c.items(), key=lambda x: -x[1]): print('%4d %s' % (n, k))
OKT = ('ready', 'ready_madeup', 'closure_ready', 'closure_madeup')
x = collections.Counter(('tinst ' + ('ready' if r['tinst'] in OKT else ('needs_verifier' if 'needs_verifier' in r['tinst'] else ('Q1' if r['tinst'] in ('alias', 'standin', 'closure_alias', 'closure_standin') else 'no'))), r['thin']) for r in rows.values() if r['thin'].startswith('thin_') and not r['thin'].startswith('thin_fail'))
for k, n in sorted(x.items()): print(k, n)
print('rows', len(rows)); ok_ = [r for r in rows.values() if r['thin'].split('_f6')[0] in ('thin_ready', 'thin_madeup', 'thin_alias', 'thin_standin')]
print('thin candidates', len(ok_), 'definer-screened', sum(1 for r in ok_ if 'def' in r['screened']), 'strong-data checked', sum(1 for r in ok_ if 'data' in r['screened']))
