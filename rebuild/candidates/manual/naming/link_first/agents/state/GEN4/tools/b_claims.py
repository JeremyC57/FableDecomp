#!/usr/bin/env python3
"""b_claims.py : GEN4 B exclusions (main 2026-12-21 correction): B's state/inflight/B1-B3.txt plus every row of a B kit queued in
$S/landq.txt and not in $S/landq.done (kit files from the worktree agents/B/kits/<k>, $S/codex_review/kits/<k> or the pending dir).
hp_samples/active.txt and B_LIST are NOT excluded. Writes $S/gen4/B_CLAIMS.txt (address<TAB>source)."""
import os, re, glob
S = os.environ['S']; W = os.environ.get('W', S + '/wt_gen1')
HX = re.compile(r'\b(?:0x)?([0-9a-fA-F]{8})\b'); own = {}
def add(p, tag):
    try: t = open(p, errors='replace').read()
    except OSError: return False
    for m in HX.findall(t): own.setdefault(m.lower(), tag)
    return True
B = W + '/rebuild/candidates/manual/naming/link_first/agents/B'
for f in glob.glob(B + '/state/inflight/*.txt'): add(f, 'B_state:' + os.path.basename(f))
done = {l.split('\t')[0] for l in open(S + '/landq.done') if l.strip()}
q = [l.rstrip('\n').split('\t') for l in open(S + '/landq.txt') if l.strip()]
miss = []
for p in q:
    k = p[0]
    if not k.startswith('B_') or k in done: continue
    got = False
    for d in (B + '/kits/' + k, S + '/codex_review/kits/' + k, W + '/' + p[3] + '/' + k if len(p) > 3 else ''):
        if d and os.path.isdir(d):
            for n in ('ROWS.txt', 'rows.txt', 'SELF_SYMBOLS.tsv', 'EXPECTED_MOVES.tsv', 'DESCRIPTIVE.tsv', 'ORACLE_EDITS.tsv'):
                got |= add(os.path.join(d, n), 'B_queued:' + k)
    if not got: miss.append(k)
open(S + '/gen4/B_CLAIMS.txt', 'w').write(''.join('%s\t%s\n' % kv for kv in sorted(own.items())))
print('B claims', len(own), 'kits without files:', miss)
