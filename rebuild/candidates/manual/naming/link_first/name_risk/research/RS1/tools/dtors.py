"""dtors.py: DTORS.tsv, for account C's C_SCRIPTDTOR: every destructor declaration of a class body in the row sources my patches touch. Read from out/<addr>.cpp (patched) and the patch.
in_patch: ADDED / REMOVED by the patch; kept = in the file before and after; near = the line stands in the patch's context, so deleting it first makes `git apply` fail on that hunk."""
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from base import *; import pickle
use, *_ = pickle.load(open(ME + '/work/pack.pkl', 'rb')); D = re.compile(r'^\s*(?:(?:public|private|protected)\s*:\s*)?(virtual\s+)?~(\w+)\s*\(\s*(?:void)?\s*\)\s*(;|\{|:)'); T = []; c = collections.Counter()
C1 = collections.defaultdict(set); [C1[re.search(r'[0-9a-f]{8}', r['file_or_row'])[0]].add(re.search(r'~(\w+)', r['old'])[1]) for r in rd('work/c1_edits.tsv') if r['method'] == 'auto_nodtor']   # account C, agents/C/plans/C1/EDITS.tsv
from judge import judge
BO = pickle.load(open(ME + '/work/prove_both.pkl', 'rb')) if os.path.exists(ME + '/work/prove_both.pkl') else {}
P = {os.path.basename(f)[:-5]: f for f in glob.glob(ME + '/patches/G*/*.diff')}; grp = {o: os.path.basename(os.path.dirname(f)) for o, f in P.items()}
for o in use:
    d = open(P[o], encoding='utf-8', errors='replace').read().split('\n'); add, rem, ctx = ([l[1:].rstrip('\r') for l in d if l[:1] == k and not l.startswith(k * 3)] for k in '+- ')
    L = open(f'{ME}/out/{o}.cpp', encoding='utf-8', errors='replace').read().replace('\r', '').split('\n'); seen = []
    for st, src_ in (('ADDED', add), ('kept', L), ('REMOVED', rem)):
        for l in src_:
            m = D.match(l)
            if not m or st == 'kept' and l in add: continue
            v = 'virtual ' if m[1] else ''; T.append([o, grp[o], m[2], st, f'{v}~{m[2]}()' + (';' if m[3] == ';' else ' { ... }'), 'near' if st == 'kept' and l in ctx else '', *(('yes', 'not tried' if o not in BO else judge(o, BO[o]) or 'proven') if m[2] in C1.get(o, ()) and st != 'REMOVED' else ('', ''))]); c[st, 'declared' if m[3] == ';' else 'with body', T[-1][5]] += 1
W_ = lambda f, h, r: open(ME + '/' + f, 'w', encoding='utf-8').write('\n'.join('\t'.join(map(str, x)) for x in [h] + r) + '\n'); W_('DTORS.tsv', ['row', 'group', 'class', 'in_patch', 'declaration', 'position', 'c1_deletes_it', 'both_edits_together'], T); print(c, len({t[0] for t in T}), 'rows'); print(collections.Counter((t[1][:7], t[3]) for t in T if t[3] != 'kept')); print('C1 overlap', collections.Counter((t[1][:9], t[3], t[5], t[7][:60]) for t in T if t[6]))
