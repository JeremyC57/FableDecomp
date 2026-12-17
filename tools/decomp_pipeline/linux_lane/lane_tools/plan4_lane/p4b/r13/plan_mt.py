# plan_mt.py: the 131 nf426 count-equal multi-T HOLD rows -> per-address best-guess placement (coordinator ruling 2026-12-17, item 3):
# retail VC7.1 /O1-/O2 emits the TU's out-of-line Release copies as one group before the ~CDefPointer group (NF426 toys; retail
# tc_register's two runs of 28), T order inside each group = the FableWin.pdb module's order of that member (its /Od listing).
import re, collections, sys
R = '/tmp/claude-0/s/998039617953/scratchpad/wt_p4b13'
FT = R + '/rebuild/candidates/manual/pending/2026-11-25_nf426_handback/FAMILY_TABLE.tsv'
rows = [l.rstrip('\n').split('\t') for l in open(FT)][1:]
mt = [r for r in rows if r[6] == 'HOLD' and r[7].startswith('count-equal multi-T')]
by = collections.defaultdict(list)
for r in mt: by[r[3]].append(r)
mods = collections.defaultdict(list)
for l in open(R + '/ghidra_out/fablewin_obj_functions.tsv', encoding='utf-8', errors='replace'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 5 and q[0] in by: mods[q[0]].append((int(q[1]), q[5]))
bound = set(l.split('\t')[0] for l in open(R + '/rebuild/oracles/reloc_bindings.tsv', encoding='utf-8')) | \
        set(l.split('\t')[1] for l in open(R + '/rebuild/oracles/self_symbols.tsv', encoding='utf-8') if '\t' in l)
def mangle_T(t):
    parts = t.split('::'); return 'V' + '@'.join(reversed(parts)) + '@@'
out = []; skip = []
EXTRA = {'debug\\tc_register.obj': ['004d9b9f'], 'debug\\tc_in_game_menu.obj': ['00485015']}   # same-shape copies inside the TU span
OWN = set(l.split('\t')[0] for l in open(R + '/rebuild/candidates/manual/naming/plan5/assign/b/D5_shared_counted_pointer.tsv'))
def mang(t, c):
    parts = t.split('::'); return ('$$CB' if c else '') + 'V' + '@'.join(reversed(parts)) + '@@'
for tu, rs in sorted(by.items()):
    mem = []
    for i, n in sorted(mods[tu]):
        m = re.match(r'^CDefPointer<(.+?)( const )?>::(Release|~CDefPointer<.*>)$', n)
        if m: mem.append((m.group(3) == 'Release', m.group(1), bool(m.group(2))))
    civ = [n for i, n in mods[tu] if re.match(r'^CIVCountedPointer<.*>::(Release|~)', n)]
    addrs = sorted(set([r[0] for r in rs] + EXTRA.get(tu, [])))
    why = []
    if civ: why.append('module has CIVCountedPointer copies')
    if len(addrs) != len(mem) or int(rs[0][4]) != len(addrs): why.append('copies %d, retail %s, module names %d' % (len(addrs), rs[0][4], len(mem)))
    if why: skip.append((tu, len(addrs), '; '.join(why))); continue
    order = [x for x in mem if x[0]] + [x for x in mem if not x[0]]
    for k, (a, (isr, t, c)) in enumerate(zip(addrs, order)):
        sym = ('?Release@?$CDefPointer@%s@@QAEXXZ' if isr else '??1?$CDefPointer@%s@@QAE@XZ') % mang(t, c)
        out.append([a, 'Release' if isr else 'dtor', t + (' const' if c else ''), sym, tu, str(k), str(len(addrs)),
                    'BOUND' if sym in bound else '-', 'own' if a in OWN else 'NOT_B'])
open(sys.argv[1], 'w').write(''.join('\t'.join(x) + '\n' for x in out))
for s in skip: print('SKIP', *s)
print(len(out), 'placed;', sum(1 for x in out if x[7] == 'BOUND'), 'already bound')
