#!/usr/bin/env python3
# precheck.py SCREEN.tsv OUT.tsv : per EQ pair, the no-build checks before building (run from the worktree root, FABLE_ROOT = it).
#  - census pairs of both rows (census cache; a row with no cache entry at its current text is flagged MISS);
#  - every (symbol, target) the thunk row binds, and the other binders (census) and table lines (reloc_bindings) of each;
#  - stand-in spellings whose last binder is the thunk row (they leave with it: table delete + possible move at that address);
#  - landed includers of the thunk row's file and of the initializer's file (case-insensitive), and "owner TU" text copies naming either;
#  - pending kits (pending/2026-12-15_plan3/*/FILES.tsv, OWNERS.tsv) naming either row.
import os, re, sys, glob, collections
R = os.getcwd(); S = os.environ['S']
sys.path.insert(0, 'tools/decomp_pipeline/linux_lane/lane_tools/naming_batch')
import census_pairs as CP
scr, outp = sys.argv[1], sys.argv[2]
ent = CP.catalog(R)
P_, miss = CP.pairs(R, S + '/census/cache', ent=ent); B = CP.binders(P_)
tab = collections.defaultdict(list)
for l in open('rebuild/oracles/reloc_bindings.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    q = l.split('\t')
    if len(q) > 2: tab[(q[0], q[1].lower())].append(q[2].lower())
# text index of every landed source and test, for includers and copies
files = glob.glob('rebuild/src/compiled/**/*.cpp', recursive=True) + glob.glob('rebuild/tests/**/*.cpp', recursive=True)
INC = re.compile(r'^\s*#\s*include\s*"([^"]+)"', re.M)
incl = collections.defaultdict(set); txt = {}
for f in files:
    t = open(f, encoding='utf-8', errors='replace').read()
    for m in INC.findall(t):
        if 'src/compiled/' in m: incl[m.split('src/compiled/', 1)[1].lower()].add(f)
    if 'owner TU' in t or 'verbatim' in t.lower(): txt[f] = t
pend = {}
for d in glob.glob('rebuild/candidates/manual/pending/2026-12-15_plan3/*/'):
    s = ''
    for fn in ('FILES.tsv', 'OWNERS.tsv', 'ROWS.txt'):
        if os.path.exists(d + fn): s += open(d + fn, errors='replace').read().lower()
    pend[os.path.basename(d.rstrip('/'))] = s
landed = set(l.split()[0] for l in os.popen("git log --format=%s origin/FullDecomp | grep -o 'PLAN3 kit [A-Z0-9_]*' | awk '{print $3}'").read().split('\n') if l)
out = open(outp, 'w')
out.write('datum\tinit\tthunk\tinit_cache\tthunk_cache\tthunk_pairs\tlast_binder_standins\tother_binders\tincluders_thunk\tincluders_init\tcopies\tpending\n')
for l in open(scr).read().splitlines()[1:]:
    q = l.split('\t')
    if q[3] != 'EQ': continue
    d, a, t = q[0], q[1], q[2]
    tp = P_.get(t, []); last = []; oth = []
    for s, g in tp:
        bs = B.get((s, g), set()) - {t}; tl = tab.get((s, g), [])
        if not bs: last.append(f'{s}@{g}(table:{",".join(tl) or "-"})')
        else: oth.append(f'{s}@{g}:{len(bs)}')
    it = sorted(incl.get(ent[t]['Source'].lower(), ())); ii = sorted(incl.get(ent[a]['Source'].lower(), ()))
    cp = sorted(f for f, x in txt.items() if (t in x or a in x or t.upper() in x or a.upper() in x) and not f.endswith(ent[t]['Source']) and not f.endswith(ent[a]['Source']))
    pk = sorted(k for k, s in pend.items() if (t in s or a in s) and k not in landed)
    out.write('\t'.join([d, a, t, 'MISS' if a in miss else 'ok', 'MISS' if t in miss else 'ok', ';'.join(f'{s}@{g}' for s, g in tp), ';'.join(last) or '-',
                         ';'.join(oth) or '-', ','.join(it) or '-', ','.join(ii) or '-', ','.join(cp) or '-', ','.join(pk) or '-']) + '\n')
