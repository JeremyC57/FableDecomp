#!/usr/bin/env python3
"""kitscreen.py KITDIR... : the cheap (no compile) AUTO1 screens on a built respell kit (LF22 / PB1 tinst kits), against the tracker
dump BASE.json: (1) step 4: rows with a LOCAL_MODEL_CLEANUP line that are not in HDR_AS_HEAD.txt (strict regrade refuses them);
(2) step 8: HAND callee lines whose target is outside the kit and does not already carry the new spelling; (3) direction: the tracker
names a PDB spelling for the address and the kit's new self is another spelling; (4) step 3c: the new self is another address's self."""
import sys, os, re, csv, json, collections
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
B = json.load(open(S + '/auto1/work/base_r40.json'))
import pickle as _pk
REV = _pk.load(open('/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/auto1/work/idx_r40b.pkl', 'rb'))[2]   # census reverse index: target -> [(binder, spelling)]
BASE = B
def spell(t):
    """spelling -> set of owners ('self' or binder addresses) of tracker address t"""
    r = B.get(t); out = {}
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
selfof = collections.defaultdict(set)
for t, r in B.items():
    if r.get('self_leaf'): selfof[r['self_leaf']].add(t)
print('kit\trows\tstep4_strict_header\tstep8_callee\twrong_direction\tstep3c_other_self\tany_screen\tclean_of_screens')
for K in sys.argv[1:]:
    rows = {}
    for l in open(K + '/SELF_SYMBOLS.tsv'):
        q = l.rstrip('\n').split('\t')
        if q and re.fullmatch(r'[0-9a-f]{8}', q[0]): rows[q[0]] = q[1]
    hah = set(open(K + '/HDR_AS_HEAD.txt').read().split()) if os.path.exists(K + '/HDR_AS_HEAD.txt') else set()
    cl = set()
    if os.path.exists(K + '/LOCAL_MODEL_CLEANUP.tsv'):
        for l in open(K + '/LOCAL_MODEL_CLEANUP.tsv'):
            q = l.split('\t')
            if re.fullmatch(r'[0-9a-f]{8}', q[0]): cl.add(q[0])
    s4 = (cl - hah) & set(rows)
    s8 = set()
    hp = K + '/logs/HAND.tsv'
    if os.path.exists(hp):
        for l in open(hp):
            q = l.rstrip('\n').split('\t')
            if len(q) < 4 or q[0] == 'owner' or q[0] not in rows: continue
            t = q[3].lower()
            if not re.fullmatch(r'[0-9a-f]{8}', t) or t in rows: continue
            if grows(q[0], q[2], t): s8.add(q[0])
    def home_elsewhere(a, s):   # the PDB spelling is an agree_pdb self at another address: the label at a is propagated (PB1_TOKRESP_2)
        return any(B[x]['status'] == 'agree_pdb' for x in selfof.get(s, set()) - {a})
    dr = set(a for a, x in rows.items() if (B.get(a) or {}).get('pdb_spelling') and B[a]['pdb_spelling'] != x and not home_elsewhere(a, B[a]['pdb_spelling']))
    s3 = set(a for a, x in rows.items() if selfof.get(x, set()) - {a})
    bad = s4 | s8 | dr | s3
    print('\t'.join([os.path.basename(K), str(len(rows)), str(len(s4)), str(len(s8)), str(len(dr)), str(len(s3)), str(len(bad)), str(len(rows) - len(bad))]))
    open(S + '/auto1/work/kitscreen_%s.tsv' % os.path.basename(K), 'w').write(''.join('%s\t%s\n' % (a, ','.join(n for n, s in (('step4', s4), ('step8', s8), ('direction', dr), ('step3c', s3)) if a in s)) for a in sorted(rows)))
