#!/usr/bin/env python3
"""owned.py CLASSES.tsv OUT.tsv : GEN3 exclusions per candidate row (brief step 3). Sources:
  inflight:<f>  every $S/p7_inflight/*.txt except GEN1.txt (and *.bak*)
  hp            $S/hp_samples/active.txt
  B_LIST        agents/B/B_LIST.tsv (worktree HEAD)
  B_kit:<k>     agents/B/kits/<k>/{ROWS.txt,rows.txt,SELF_SYMBOLS.tsv,EXPECTED_MOVES.tsv} (shipped / queued kits)
  B_state:<f>   agents/B/state/inflight/*.txt (claims at pause)
Writes OUT.tsv: address, class, sub, owners (; joined) for every CLASSES row with at least one owner."""
import os, sys, re, glob, csv, collections
S = os.environ['S']; W = os.environ.get('W', S + '/wt_gen1')
HX = re.compile(r'\b(?:0x)?([0-9a-fA-F]{8})\b')
own = collections.defaultdict(set)
def add(path, tag):
    try: txt = open(path, errors='replace').read()
    except OSError: return
    for m in HX.findall(txt): own[m.lower()].add(tag)
for f in glob.glob(S + '/p7_inflight/*.txt'):
    b = os.path.basename(f)
    if b == 'GEN1.txt' or '.bak' in b or 'released' in b: continue
    add(f, 'inflight:' + b)
# GEN4 (main 2026-12-21 correction): hp_samples/active.txt is a copy of B_LIST, not B's claims: not excluded
B = W + '/rebuild/candidates/manual/naming/link_first/agents/B'
# B_LIST dropped (owner 2026-12-21, EXTRA_RULES 7175c6b3d3: B's band is open while B is paused); B's kits and in-flight state stay excluded
import subprocess; subprocess.run([sys.executable, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'b_claims.py')], check=True, stdout=subprocess.DEVNULL)
add(S + '/gen4/B_CLAIMS.txt', 'B_claim')   # B state/inflight B1-B3 + queued-not-landed B kits
add(S + '/gen4/EXCLUDE_LF21.txt', 'LF21_pairkit')   # main 2026-12-21: LF21's R-B1-4 / list-twin pair kits
# main 2026-12-21: agent rows are never generated, whoever claims them (first column only: the evidence columns name other addresses)
for _f, _t in ((S + '/gen4/AGENT_ROWS.tsv', 'AGENT_ROWS'), (S + '/gen4/HELD_CONFLICT.tsv', 'HELD')):
    if os.path.exists(_f):
        for _l in open(_f).read().splitlines()[1:]:
            if _l.strip(): own[_l.split('\t')[0].lower()].add(_t)
n = 0
with open(sys.argv[2], 'w') as o:
    o.write('address\tclass\tsub\towners\n')
    for r in csv.DictReader(open(sys.argv[1]), delimiter='\t', quoting=csv.QUOTE_NONE):
        a = r['address']
        if a in own:
            o.write('\t'.join([a, r['class'], r['sub'], ';'.join(sorted(own[a]))]) + '\n'); n += 1
print('owned candidate rows:', n)
