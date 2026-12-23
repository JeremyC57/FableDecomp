"""rowfix.py: landed rows whose own name no class table can hold (free functions, a class without its outer class, made-up names), with the
right name. Writes work/rowfix.tsv: address, landed, right, evidence. Right = table class + method of the slot, and the name is in a PDB name set."""
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from vt import *; import json, pdbn, slots
from want import SELF
want = json.load(open(ME + "/work/want.json")); fix = {}; op = []; taken = set()
# overloads: the landed row's own parameter says which of the two
MAN = {'007ad7d0': '?TransferOut@?$CPersistContext_TransferableComponent@W4EScriptingStateGroups@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z', '0089f9e0': '?CreateEffect@CGameScriptInterface@@UBE?AVCScriptThing@@ABVCCharString@@ABVC3DVector@@0M_N2@Z', '0089f910': '?CreateEffect@CGameScriptInterface@@UBE?AVCScriptThing@@ABVCCharString@@ABV2@00_N2@Z'}
ST = {i: re.search(r'(\w+)\s*\(', t).group(1) for i, (t, a) in slots.header_slots('CScriptThing').items()}
RB = {i: re.search(r'(\w+)\s*\(', t).group(1) for i, (t, a) in slots.header_slots('CScriptGameResourceObjectScriptedThingBase').items()}
IDX = collections.defaultdict(list)
for k in pdbn.SETS:
    for n in pdbn.SETS[k]:
        s = scope(n)
        if s: IDX[s, method(n)].append(n)
import pdbintro as PI
rec = PI.load(S + '/pdb/debug tlc/Ego_r.pdb'); CLS = PI.cls(rec); NAME = {}
for _i, (_k, _r) in rec.items():
    if _k in (0x1504, 0x1505): NAME[_i] = PI.s(_r, PI.num(_r, 16))[0]
USED = collections.defaultdict(set)
for _a, _n in SELF.items(): USED[_n].add('%08x' % _a)
def bases(c):
    fl = CLS.get(c); r = rec[fl][1] if fl else b''
    if len(r) > 8 and struct.unpack_from('<H', r, 0)[0] == 0x1400: return [NAME.get(struct.unpack_from('<I', r, 4)[0])]
    return []
def chain(p, i):
    c, L_ = p, []
    while c and c not in L_: L_.append(c); c = (bases(c) or [None])[0]
    m = {n for c in L_ if c in CLS for off, n, _ in PI.intro(rec, CLS[c]) if off == 4*i and n != '__vecDelDtor' and n[0] != '~'}
    return sorted({x for c in L_ for n in m for x in IDX.get((c, n), []) if tail(x) and re.search(r'@@[EMU][AB]E', x)})
def pass_():
  op.clear()
  for t, v in want.items():
    p = scope('?x@' + t[4:])
    for ra, w in v.items():
        for i, (a, ln, rn, why) in enumerate(w['slots']):
            if a == '00bfea08' or not ln: 
                if not ln: op.append((t, i, a, 'no landed row'))
                continue
            if w['fam']:
                if rn and rn != ln: fix.setdefault(a, (ln, rn, why.replace('override ', '') + f'; slot {i} of {t[4:]} at {ra}'))
                continue
            if pdbn.sets(ln): continue
            if a in MAN: fix.setdefault(a, (ln, MAN[a], '+'.join(pdbn.sets(MAN[a])) + f'; same function, letters or parameter by the row; slot {i} of {t[4:]} at {ra}')); continue
            c = []
            if p and i == 0 and re.search(r'eleting_?[dD]estructor|ScalarDeletingDestructor', ln): c = ['??_G%s@@UAEPAXI@Z' % '@'.join(reversed(p.split('::')))]
            elif len(w['slots']) == 79 and i in ST: c = [x for x in IDX.get((p, ST[i]), [])]
            elif p == 'CScriptGameResourceObjectScriptedThingBase': c = [x for x in IDX.get((p, RB[i]), [])]
            c = sorted(set(c)); h = [x for x in c if pdbn.sets(x)]
            if len(h) == 1: fix.setdefault(a, (ln, h[0], '+'.join(pdbn.sets(h[0])) + f'; slot {i} of {t[4:]} at {ra}'))
            elif len(c) == 1: fix.setdefault(a, (ln, c[0], f'no PDB set, compiler name by rule; slot {i} of {t[4:]} at {ra}'))
            else:
                h = chain(p, i) if t.endswith('@@6B@') and p else []
                h = [x for x in h if (x not in USED or a in USED[x]) and x not in taken]
                if len(h) == 1: fix.setdefault(a, (ln, h[0], '+'.join(pdbn.sets(h[0])) + f'; PDB table offset 0x{4*i:x} of {p}; slot {i} of {t[4:]} at {ra}'))
                else: op.append((t, i, a, ln, h[:3]))
pass_(); taken = {x[1] for x in fix.values()}
pass_()
# one address, several classes: the retail code is one function, so no table class may claim it
by = collections.defaultdict(set)
for t, v in want.items():
    for ra, w in v.items():
        for i, s in enumerate(w['slots']): by[s[0]].add(t)
with open(ME + '/work/rowfix.tsv', 'w') as f:
    for a, (l, r, e) in sorted(fix.items()): f.write('\t'.join((a, l, r, e, '%d table(s)' % len(by[a]))) + '\n')
print(len(fix), 'row names'); [print('  open', x) for x in sorted(set(str(x) for x in op if x[2] not in fix))]
print([(a, len(by[a]), l) for a, (l, r, e) in fix.items() if len(by[a]) > 1])
