#!/usr/bin/env python3
"""tier2.py : final class of every generator (tinst3) row = tier.py tier + the checks the first run lacked (AUTO1 run 2):
 direction.tsv (naming direction), xclass.tsv (what the caller spelling rests on), probe2.jsonl (pre-gate screens: step 4 strict headers,
 step 5 reached no-home copy, step 6 vftable, step 6b differing definer, step 8 callee spelling new to its address).
Output work/tier2.tsv: address tier form verdict reasons kitable ; verdict is the FIRST failing check in gate order, or
 ready            passes every screen; tracker-moving (tier A / A_local / B whose HEAD text already warns)
 ready_madeup     same, but the caller spelling rests on a made-up scope (address-named namespace, invented class): owner question Q2
 needs_verifier   tier B row clean at HEAD: refused by the strict regrade until verify_and_land honours LOCAL_MODEL_CLEANUP (tool fix F1)
 alias / standin  tier C / D rows that pass the screens (owner Q1; link-fix only)
 closure          the only failing screen is a callee spelling whose target is itself a ready generator row with that spelling (same kit)
 hand:<why>       wrong direction, X2, O, C_multi, 6b differing copy, vftable, reached no-home copy, callee outside the pool"""
import sys, os, csv, json, collections
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/auto1/'
def tsv(p): return {r['address']: r for r in csv.DictReader(open(p), delimiter='\t')}
T = tsv(S + 'work/pid3_tier.tsv'); D = tsv(S + 'work/direction.tsv'); X = tsv(S + 'work/xclass.tsv')
P = {}
for l in open(S + 'work/probe2.jsonl'):
    r = json.loads(l); P[r['T']] = r
import re
BASE = json.load(open(S + 'work/base_r40.json'))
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
for a_, p_ in P.items():   # recompute the callee status: 'new' only when the target really gains a spelling (see kitscreen.py grows)
    for c_ in p_.get('callees', []):
        if c_['st'] == 'new' and not grows(a_, c_['sym'], c_['t']): c_['st'] = 'swap'
PK = {}   # probe2b.py: pick-any copies the generated object emits that differ from retail and that the HEAD object lacks under that name
if os.path.exists(S + 'work/probe2b.jsonl'):
    for l in open(S + 'work/probe2b.jsonl'):
        r_ = json.loads(l); PK[r_['T']] = r_.get('neq_new') or []
def screens(a):
    """-> list of (step, why) the stock gate would stop on, from probe2"""
    p = P.get(a); out = []
    if not p: return [('?', 'not probed')]
    if p.get('err'): return [('?', 'probe: ' + p['err'])]
    t = T[a]
    gained = [c for c in p['hdr_new'] if c not in p['hdr_head']]
    if gained and not p['hdr_head']: out.append(('4', 'strict_header: gains %d shared-header class model(s), HEAD text clean' % len(gained)))
    defs = set(p.get('defs_extra', []))
    # step 6 (vtgate2): a vftable under a made-up class (address token) is "retail vftable not found" (P1: 5 of 5). A vftable under a real
    # class name passed once (00808470) and stopped once at step 5 through its ??_G copy (00c464f0): flagged as a risk, not excluded.
    import re as _re
    vts = [s for s in defs if s.startswith('??_7')]
    if any(_re.search(r'_[0-9a-fA-F]{8}@', s) for s in vts): out.append(('6', 'vftable under a made-up class: ' + vts[0][:50]))
    elif vts and any(s.startswith('??_G') or s.startswith('??_E') for s in defs): out.append(('5', 'vftable + deleting-destructor copy reached through a slot (%s)' % vts[0][:40]))
    if PK.get(a): out.append(('5pk', 'new NEQ pick-any copy %s' % PK[a][0][:70]))   # respell_batch build and gate step 5 (P4: 14 of 24 screened rows)
    for d in p['definers']:
        if d['v'] == 'STRONG' or (d['v'] == 'DIFF' and d.get('ref')): out.append(('6b', 'definer %s %s' % (d['D'], d['v'])))
    for c in p['callees']:
        if c['st'] == 'new': out.append(('8', 'callee %s gains spelling' % c['t']))
    return out
import pickle as _pk2
try: HINC = _pk2.load(open(S + 'work/includers_r40.pkl', 'rb'))   # rows that a landed row includes (thin children): replacing their source breaks the includer (P4: regrade 7/8)
except OSError: HINC = {}
rows = {}
for a, t in T.items():
    if t['clean'] != 'y': continue
    tier = t['tier']; d = D.get(a, {}).get('verdict', ''); xc = X.get(a, {}).get('xclass', '')
    sc = screens(a) if tier not in ('S',) else []
    why = []
    if tier == 'S': v = 'done_self_is_X'
    elif tier == 'X2': v = 'hand:X_is_other_self'
    elif tier == 'O': v = 'hand:old_self_binders'
    elif d.startswith('BAD') or d == 'both_pdb': v = 'hand:wrong_direction'; why.append(d)
    elif tier == 'C_multi': v = 'hand:third_multitarget'
    elif a in HINC: v = 'hand:has_includer'; why.append('included by ' + ','.join(HINC[a][:3]))
    else:
        hard = [s for s in sc if s[0] in ('?', '5pk', '6', '6b')]   # '5' (vftable + ??_G copy under a real class) is a risk note only: 00808470 passed with one
        cal = [s for s in sc if s[0] == '8']; hdr = [s for s in sc if s[0] == '4']
        if hard: v = 'hand:' + {'5pk': 'pk_debt', '6': 'vftable', '6b': 'differing_definer', '?': 'probe_fail'}[hard[0][0]]
        elif cal: v = 'callee'    # resolved below (closure)
        elif hdr: v = 'needs_verifier'
        else: v = {'C': 'alias', 'D': 'standin'}.get(tier, 'ready_madeup' if xc == 'madeup' else 'ready')
        why += ['%s:%s' % s for s in sc]
    rows[a] = dict(address=a, tier=tier, form=t['form'], verdict=v, xclass=xc, direction=d, why=' ; '.join(why), sc=sc)
# closure: a callee row is acceptable when its target is a row that itself ends ready / ready_madeup / needs_verifier / alias / standin with X == that spelling
OKV = ('ready', 'ready_madeup', 'needs_verifier', 'alias', 'standin')
chg = True
while chg:
    chg = False
    for a, r in rows.items():
        if r['verdict'] != 'callee': continue
        p = P[a]; ok = True; pend = False
        for c in p['callees']:
            if c['st'] == 'new':
                tr = rows.get(c['t'])
                if tr and T[c['t']]['X'] == c['sym'] and tr['verdict'] in OKV + ('closure',): continue
                if tr and T[c['t']]['X'] == c['sym'] and tr['verdict'] == 'callee': pend = True; continue
                ok = False
        if not ok: r['verdict'] = 'hand:callee_outside_pool'; chg = True
        elif not pend:
            hdr = [s for s in r['sc'] if s[0] == '4']
            r['verdict'] = 'closure_needs_verifier' if hdr else ('closure_' + {'C': 'alias', 'D': 'standin'}.get(r['tier'], 'madeup' if r['xclass'] == 'madeup' else 'ready')); chg = True
for r in rows.values():
    if r['verdict'] == 'callee': r['verdict'] = 'hand:callee_cycle'
w = open(S + 'work/tier2.tsv', 'w'); w.write('address\ttier\tform\tverdict\txclass\tdirection\twhy\tscreens\n')   # screens: every gate step a screen fires on, whatever the verdict (for the backtest)
for a in sorted(rows): r = rows[a]; w.write('\t'.join([a, r['tier'], r['form'], r['verdict'], r['xclass'], r['direction'], r['why'][:300], ','.join(sorted(set(s[0] for s in r['sc'])))]) + '\n')
c = collections.Counter((r['tier'], r['verdict']) for r in rows.values())
for k, n in sorted(c.items()): print('%-8s %-28s %d' % (k[0], k[1], n))
print('probed', len(P), 'clean rows', len(rows))
