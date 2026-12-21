# owned2.py ADDR... : who claims each address (main's 12-21 correction): p7_inflight/*.txt (LF1.txt reported as mine), B's real claims
# (agents/B/state/inflight/B1-3.txt at origin FullDecomp) and rows of kits queued but not landed (landq.txt minus landq.done: FILES.tsv paths,
# EXPECTED_MOVES / KIT addresses of the kit dir in codex_review/kits or wt_coord pending). hp_samples/active.txt is NOT a claim.
import re, glob, sys, subprocess, os
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
own = {}
def add(f, tag):
    try:
        for l in open(f, errors='replace'):
            for m in re.finditer(r'(?:0x)?([0-9a-fA-F]{8})\b', l): own.setdefault(m.group(1).lower(), set()).add(tag)
    except FileNotFoundError: pass
for f in glob.glob(S + '/p7_inflight/*.txt'): add(f, os.path.basename(f))
for b in ('B1', 'B2', 'B3'):
    t = subprocess.run(['git', '-C', S + '/wt_lf3', 'show', 'FETCH_HEAD:rebuild/candidates/manual/naming/link_first/agents/B/state/inflight/%s.txt' % b], capture_output=True, text=True).stdout
    for m in re.finditer(r'\b([0-9a-fA-F]{8})\b', t): own.setdefault(m.group(1).lower(), set()).add('B:' + b)
done = set(l.split('\t')[0] for l in open(S + '/landq.done'))
for l in open(S + '/landq.txt'):
    k = l.split('\t')[0]
    if k in done: continue
    for d in [S + '/codex_review/kits/' + k] + glob.glob(S + '/wt_coord/rebuild/candidates/manual/pending/*/' + k):
        for f in ('FILES.tsv', 'EXPECTED_MOVES.tsv', 'SELF_SYMBOLS.tsv'): add(d + '/' + f, 'queued:' + k)
for a in sys.argv[1:]:
    a = a.lower(); print(a, ','.join(sorted(own.get(a, []))) or 'free')
