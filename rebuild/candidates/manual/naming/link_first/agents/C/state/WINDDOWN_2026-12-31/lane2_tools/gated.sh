# gated.sh KIT : after GATES_PASS: the gate's line into the README (stage unchanged), selreadme.py, sha
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$1; X=$S/codex_review/kits/$K; tail -1 $X/logs/land_check.log | grep -qE "^KIT_${K}_(GATES_PASS|BUILDER_PASS [0-9a-f]{40})$" || { echo "no pass line"; exit 1; }; export BLD=$(tail -1 $X/logs/land_check.log | grep -c BUILDER_PASS)
# main, 2026-12-30 (as lane 1's t/passed.sh): the gate's own list of outside copies goes into the kit whenever step 6b lists one, with its number checked; without it the store tool stops
n=$(sed -n 's/.*, \([0-9]*\) pre-existing outside copies listed.*/\1/p' $X/logs/land_check.log | tail -n1); o=${GATED_RUN:-$L/run_$K}/OUTSIDE_COPIES.txt
if [ -z "$n" ]; then echo "GATED STOP: the gate log has no new-self line"; exit 1
elif [ "$n" != 0 ]; then [ -s $o ] && [ "$(grep -c '^OUTSIDE' $o)" = "$n" ] || { echo "GATED STOP: step 6b lists $n copies, $o has $(grep -c '^OUTSIDE' $o 2>/dev/null)"; exit 1; }; cp $o $X/logs/OUTSIDE_COPIES.txt; echo "OUTSIDE_COPIES.txt: $n lines into the kit"; fi
for p in $X/README.md $L/extra/$K/README.md; do python3 - $p $(cat $X/logs/GATED_AT.txt) <<'P'
import sys,re,os
p=sys.argv[1]; t=open(p).read(); s='- Full gate, all steps, on this stage: GATES_PASS on %s (`logs/land_check.log`).\n'%sys.argv[2]
if os.environ['BLD']=='1': s="- The builder's check (LAND_BUILDER=1: steps 0 to 6b, the tracker, the size guard) passed on this stage on %s (`logs/land_check.log`); the full gate runs once, at the landing.\n"%sys.argv[2]
t=re.sub(r'- (Full gate, all steps, on this stage: GATES_PASS|The builder.s check \(LAND_BUILDER=1: steps 0 to 6b, the tracker, the size guard\) passed on this stage)[^\n]*\n','',t); m=re.search(r'- \*\*Selection change \(step 7d\)[^\n]*\n',t)
if m is None and '/extra/' in p: raise SystemExit   # an extra README that only holds the lines for respell_batch.py --harmless (C_STREAMTAB_1)
if m is None: raise SystemExit('README without a Selection change line: gate line by hand')   # 2026-12-27: open(..,'w') first had emptied the README of C_STREAMCTOR_1
n=t[:m.end()]+s+t[m.end():]; open(p,'w').write(n)
P
done; python3 $S/research/selreadme.py $X; bash $L/tools/hashes.sh $K | tail -1
