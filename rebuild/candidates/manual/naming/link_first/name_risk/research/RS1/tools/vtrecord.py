#!/usr/bin/env python3
"""vtrecord.py KIT_OUT HEAD.txt NOW.txt ADDR write|check : the record EXTRA_RULES allows for a table with RTTI (GEN_GDEL_2 0x00B3ACD0): every slot has the home's name and only the unit's own
pick-any copy of a class's `??_G` differs from its home, that copy is comdat_cmp IDENTICAL to the one in HEAD's object, and it is the table's only BAD line. Any other table of the row must be OK
or word for word HEAD's. `write` adds the row to KIT_OUT/VT_ACCEPT.tsv, KIT_OUT/logs/vt_<addr>.expected and one line per copy to KIT_OUT/T3_ADD.tsv. Run from the worktree root. Exit 0 = the rule holds;
the last output line names the number of tables concerned (the rule was written for one)."""
import os, re, subprocess, sys
K, H, N, a, mode = sys.argv[1:6]; C = 'tools/decomp_pipeline/linux_lane/lane_tools/coordinator'; sys.argv = ['x']
def read(p):
    T = {}; cur = None; mask = lambda s: re.sub(r'A0x[0-9a-f]{8}', 'A0x', s)
    for l in open(p, errors='replace').read().split('\n'):
        l = mask(l)
        if l.startswith(('GATE2', 'VTG_EXTRA')) or not l.strip(): continue
        if l.startswith('  '): T[cur].append(l); continue
        l = re.sub(r'^\S+\.obj ', '', l); cur = l.split(' ')[0]; T[cur] = [l]
    return T
h, n = read(H), read(N); cop = []
for t, L in sorted(n.items()):
    bad = [l for l in L[1:] if not re.match(r'\s*[0-9]+ OK ', l) and not re.match(r'\s*(BOUND|END) ', l)]
    if re.search(r' OK notes \d+$', L[0]): continue
    if [l for l in h.get(t, []) if not re.match(r'\s*[0-9]+ OK ', l)] == [l for l in L if not re.match(r'\s*[0-9]+ OK ', l)]: continue
    m = re.match(r'\s*\d+ BAD ([0-9a-f]{8}) \?\?_[EG](\S+) NOTE \?\?_G bytes NEQ', bad[0]) if len(bad) == 1 else None
    if not m: print(a, 'no record:', t, 'has other lines:', (bad or L)[0].strip()[:160]); sys.exit(1)
    r = subprocess.run([sys.executable, C + '/kit/comdat_cmp.py', '??_G' + m[2], f'{K}/_work/obj/{a}.new.obj', f'{K}/_work/obj/{a}.head.obj'], capture_output=True, text=True)
    if r.returncode: print(a, 'no record: the copy of ??_G' + m[2], 'is not HEAD\'s'); sys.exit(1)
    cop.append((m[1], '??_G' + m[2], t))
G = {tuple(l.rstrip('\n').split('\t')[:2]) for l in open(K + '/VT_GONE.tsv')} if os.path.exists(K + '/VT_GONE.tsv') else set()   # the emitter behind the line is judged by vtbetter (its GONE stops)
gone = [t for t in h if t not in n and (a, t) not in G]
if gone: print(a, 'no record: a table left the object without a VT_GONE.tsv line:', gone[0]); sys.exit(1)
if not cop: print(a, 'no record: nothing to record'); sys.exit(1)
if mode == 'write':
    os.makedirs(K + '/logs', exist_ok=True); open(f'{K}/logs/vt_{a}.expected', 'w').write(open(N, errors='replace').read().replace(a + '.new.obj', a + '.obj'))
    p = K + '/VT_ACCEPT.tsv'; o = open(p).read() if os.path.exists(p) else ''; o = o if o.startswith('address') else 'address\tverdict\n' + o
    if not re.search('^' + a, o, re.M): open(p, 'w').write(o.rstrip('\n') + f'\n{a}\tevery slot has the home\'s name; only the unit\'s own ' + ' and '.join(x[1] for x in cop) + ' copy differs from its home, IDENTICAL to the copy in HEAD\'s object (EXTRA_RULES, GEN_GDEL_2 0x00B3ACD0); logs/vt_' + a + '.expected\n')
    p = K + '/T3_ADD.tsv'; o = open(p).read() if os.path.exists(p) else ''
    for ad, s, t in cop:
        l = f'{os.path.basename(K)}\t0x{a.upper()}\tpick-any debt (copy)\t{s}: NEQ pick-any copy (retail {ad}) in the TU of 0x{a.upper()}, at HEAD already: slot of {t}\n'
        if l not in o: o += l
    open(p, 'w').write(o)
print(a, 'RECORD', len(cop), 'copies:', ' '.join(x[1] for x in cop))
