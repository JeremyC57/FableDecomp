"""holder(address) -> 'A' / 'B' / 'B(plan)' / '': newest claim line of the repo (claims_of.py), and account B's plan lines."""
import glob, os, re, sys
W = os.environ['FABLE_ROOT']; M = W + '/rebuild/candidates/manual/'
sys.path.insert(0, W + '/tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator')
import claims_of
_T = os.environ['S'] + '/research/C5/tmp/'          # origin/FullDecomp's newest claims and plan lines when fetched there
NEW = claims_of.newest([_T + 'CLAIMS_new.tsv' if os.path.exists(_T + 'CLAIMS_new.tsv') else M + 'COORDINATION_CLAIMS.tsv']); PLAN = {}
for f in (glob.glob(_T + 'plans_new/*.tsv') or glob.glob(M + 'naming/link_first/agents/B/plans/lines/*.tsv')):
    for l in open(f, errors='replace').read().splitlines()[1:]:
        m = re.match(r'(?:0x)?([0-9a-fA-F]{8})\b', l) or re.search(r'\b(?:0x)?(00[0-9a-fA-F]{6})\b', l)
        if m: PLAN[m[1].lower()] = os.path.basename(f)[:-4]
def holder(a):
    q = NEW.get(a)
    if q and q[4].strip() == 'claimed' and q[1] != 'C': return q[1]
    return 'B(plan %s)' % PLAN[a] if a in PLAN else ''
def header(h):
    q = NEW.get(h); return q[1] if q and q[4].strip() == 'claimed' and q[1] != 'C' else ''
