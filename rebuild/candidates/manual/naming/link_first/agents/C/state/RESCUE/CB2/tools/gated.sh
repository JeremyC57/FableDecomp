# gated.sh KIT : after GATES_PASS: the gate's line into the README (stage unchanged), selreadme.py, sha
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$1; X=$S/codex_review/kits/$K; tail -1 $X/logs/land_check.log | grep -q GATES_PASS || { echo "no GATES_PASS"; exit 1; }
for p in $X/README.md $L/extra/$K/README.md; do python3 - $p $(cat $X/logs/GATED_AT.txt) <<'P'
import sys,re
p=sys.argv[1]; t=open(p).read(); s='- Full gate, all steps, on this stage: GATES_PASS on %s (`logs/land_check.log`).\n'%sys.argv[2]
t=re.sub(r'- Full gate, all steps, on this stage: GATES_PASS[^\n]*\n','',t); m=re.search(r'- \*\*Selection change \(step 7d\)[^\n]*\n',t)
if m is None and '/extra/' in p: raise SystemExit   # an extra README that only holds the lines for respell_batch.py --harmless (C_STREAMTAB_1)
open(p,'w').write(t[:m.end()]+s+t[m.end():])
P
done; python3 $S/research/selreadme.py $X; bash $L/tools/hashes.sh $K | tail -1
