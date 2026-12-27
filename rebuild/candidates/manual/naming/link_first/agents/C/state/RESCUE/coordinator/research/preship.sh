#!/bin/bash
# preship.sh KIT : every check before a hand-over; run after merging origin/FullDecomp
cd /tmp/claude-0/s/912842151751/scratchpad/wt_coord; S=/tmp/claude-0/s/912842151751/scratchpad; N=$1; K=$S/codex_review/kits/$N; D=rebuild/candidates/manual/naming/link_first/agents/C
s=$(KITS=$S/codex_review/kits bash $S/lanes/CB1/t/stagesha.sh $N); grep -qE "^$N[[:space:]]+$s" $S/research/reviewed.txt && echo "sha accepted $s" || echo "SHA NOT ACCEPTED $s"
tail -1 $K/logs/land_check.log; G=$(grep -oE "[0-9a-f]{10,40}" $K/logs/GATED_AT.txt | head -1); echo "gated at $G"
grep -E "NEQ [0-9]|SELECTION_CHANGE summary" $K/logs/land_check.log | cut -c1-110 | head -4
grep -nE "pickany|\b(HEADNEQ|NMOVES|GATEDSHA|COPIES|SELECTION|NDIFF)\b|__[A-Z]+__" $K/README.md | cut -c1-140
(cd $K/stage; find rebuild -type f | sort) > $S/research/ks.txt; echo "files $(wc -l < $S/research/ks.txt)"
git diff --name-only $G HEAD | sort | comm -12 - $S/research/ks.txt | sed 's/^/CHANGED /'
W=$(awk -F'\t' '{s[$1]=$3} END{for(k in s) if(s[k]!~/^landed/ && s[k]!~/^withdrawn/ && k!="KIT") print k}' $D/SHIPPED.tsv); echo "waiting at A:" $W
for Q in $W; do [ -d $D/kits/$Q/stage ] && (cd $D/kits/$Q/stage; find rebuild -type f | sort) | comm -12 - $S/research/ks.txt | sed "s/^/OVERLAP $Q /"; done
for Q in $(ls -d rebuild/candidates/manual/pending/2026-12-2[0-9]*/*); do [ -d $Q/stage ] && (cd $Q/stage && find rebuild -type f | sort) | comm -12 - $S/research/ks.txt | while read f; do cmp -s $Q/stage/$f $f || echo "pending DIFFERS $(basename $Q) $f"; done; done | head
python3 $S/research/shipkit.py $N --check ${SHIP_BEFORE:+--before=$SHIP_BEFORE} 2>&1 | tail -2
python3 $S/research/access.py $N 2>&1 | tail -20
r=""; for lf in $K/logs/land_check.log $S/lanes/*/$N.precheck.log $K/logs/precheck.log $S/lanes/*/$N.sd.txt $S/lanes/*/$N.pb.log $S/lanes/*/$N.step56.log $S/lanes/*/run_$N/STRONGDEF.out; do [ -f $lf ] && r=$(grep -h "new-self check.* define the self" $lf | tail -1); [ -n "$r" ] && break; done; echo "RULE3 $N: $(echo "$r" | grep -oE '[0-9]+ define the self.*' | cut -c1-200)"
python3 $S/research/pairchk.py $K/stage/rebuild/src
[ ! -s $K/rows.txt ] && echo "outside copies: header kit without rows" || echo "$r" | python3 -c "import re,sys; t=sys.stdin.read(); a=re.search(r'(\d+) define the self: (\d+) identical',t); print('STOP OUTSIDE: no step 6b result in any log of the kit' if not a else 'STOP OUTSIDE DIFFER: '+t.strip()[:160] if a[1]!=a[2] and __import__('subprocess').call(['python3','$S/research/outside_ok.py','$K',a[2],a[1]]) else 'outside copies ok')"
(cd $S/wt_coord; python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/local_models.py $S/codex_review/kits/$N 2>&1 | grep -E "^STOP|^LOCAL_MODELS" | sed "s/^STOP /STOP LOCAL MODEL /")
S=${S:-/tmp/claude-0/s/912842151751/scratchpad}; (cd $S/wt_coord && python3 $S/research/catmod.py $1 | sed "s/^lines/CATMOD lines/") || echo "STOP catmod did not run"
python3 $S/research/selreadme.py $K
python3 $S/research/viewcheck.py $K
