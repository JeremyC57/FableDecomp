#!/usr/bin/env python3
"""gates_cst.py <g_head> <g_new> <paydir_head> <paydir_new> <out.tsv> <addr...>: RHP6-1 per-row object gates, HEAD v new land-grade
objects (no bytes printed). Per row: the land grade each side; objcmp2's leaf raw-equal; the DEF delta (allowed for a census row: only
`??C?$CCountedPointer@VCScriptThing@@@@QBEPAVCScriptThing@@XZ` added pick-any; for a self row: old self removed, new self added pick-any, plus the ?A0x scaffolding helper); the UND delta
(must be empty); the bodies that differ (allowed: the respelled wrappers of the five held slots); and, for every copy of the five held
slot names in the new object, fncmp at the slot's own address (must be EQ). Lane env, repo root, python3 -I -B."""
import sys, os, glob, json, subprocess, re
T = os.path.dirname(os.path.abspath(__file__))
gh, gn, ph, pn, out = sys.argv[1:6]; addrs = sys.argv[6:]
SLOT = {'MsgIsKilledBy': '004aaaf0', 'MsgIsUsedBy': '004aab10', 'MsgIsHitBy': '004aab30', 'MsgIsHitByWithProjectileWeapon': '004aabb0',
        'MsgExpressionPerformedTo': '004aabf0', 'MsgIsTalkedToBy': '004aabd0'}
OPC = '??C?$CCountedPointer@VCScriptThing@@@@QBEPAVCScriptThing@@XZ'
def st(g, a):
    for l in open(f'{g}/done.txt'):
        f = l.split()
        if f and f[0] == a: return '_'.join(f[3:5])
    return 'NONE'
def ob(g, a):
    x = glob.glob(f'{g}/{a}/wd/*/*/{a}/{a}.obj'); return x[0] if x else None
def leaf(p, a): return json.load(open(f'{p}/{a}/payload.json'))['result']['authored'][0]['leaf']
o = open(out, 'w'); o.write('address\tland_head\tland_new\tleaf_raw_equal\tdef_delta\tund_delta\tbody_diffs\tcopies\tverdict\n')
for a in addrs:
    sh, sn = st(gh, a), st(gn, a); h, n = ob(gh, a), ob(gn, a)
    if not h or not n: o.write(f'{a}\t{sh}\t{sn}\t-\t-\t-\t-\t-\tHOLD_NO_OBJ\n'); continue
    lh, ln = leaf(ph, a), leaf(pn, a); is_self = a in SLOT.values()
    r = subprocess.run([sys.executable, '-I', '-B', f'{T}/objcmp2.py', h, n, lh, ln], capture_output=True, text=True).stdout.splitlines()
    lr = any(l.startswith('leaf_raw_equal True') for l in r)
    defs = [l for l in r if l.startswith('DEF ')]; unds = [l for l in r if l.startswith('UND ')]; bods = [l.split()[1] for l in r if l.startswith('BODY_DIFF')]
    if is_self:
        # the old stand-in self removed, the PDB self added pick-any, and the anonymous-namespace scaffolding helper (nf86 / NF326 form)
        ok_def = (len(defs) == 3 and sum(d.endswith('-> -') for d in defs) == 1
                  and any(' - -> pickany/code' in d and '@CScriptThing@@' in d for d in defs)
                  and any('?A0x' in d and ' - -> strong/code' in d for d in defs))
    else:
        ok_def = defs == [] or (len(defs) == 1 and defs[0].startswith('DEF ' + OPC + ' - -> pickany'))
    ok_body = all(re.match(r'\?(\w+)@CScriptThing@@', b) and re.match(r'\?(\w+)@', b).group(1) in SLOT for b in bods)
    cps = []
    for nm, ad in SLOT.items():
        q = subprocess.run([sys.executable, '-I', '-B', f'{T}/fncmp.py', n, f'?{nm}@CScriptThing@@', ad, '17'], capture_output=True, text=True).stdout.split('\n')
        for l in q:
            if l.startswith(('EQ', 'NEQ')): cps.append(f"{nm}:{l.split()[0]}:{l.split()[-1]}")
    ok_cp = all(':EQ:' in c for c in cps)
    good = sh.endswith('PASS') and sn.endswith('PASS') and lr and ok_def and not unds and ok_body and ok_cp
    o.write('\t'.join([a, sh, sn, str(lr), ('OK ' if ok_def else 'BAD ') + ';'.join(d[4:] for d in defs), ';'.join(u[4:] for u in unds) or '-',
                       ','.join(bods) or '-', ','.join(cps) or '-', 'ACCEPT' if good else 'HOLD']) + '\n')
print('done', out)
