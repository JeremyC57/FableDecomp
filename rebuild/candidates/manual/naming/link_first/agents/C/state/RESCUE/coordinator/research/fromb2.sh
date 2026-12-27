#!/bin/bash
# fromb2.sh KIT: fetch a kit gated on the second machine, check stage sha and gate line against my reading, store it.
S=/tmp/claude-0/s/912842151751/scratchpad; export S; K=${1:?}; cd $S/wt_coord || exit 1; git fetch -q origin FullDecomp-B; P=rebuild/candidates/manual/naming/link_first/agents/C/state/HANDOVER_TABLES/B2/kits/$K
X=$(mktemp -d $S/x_fb.XXXX); git archive origin/FullDecomp-B $P | tar -x -C $X || exit 1; N=$X/$P
sha=$(KITS=$(dirname $N) bash $S/lanes/CB1/t/stagesha.sh $K | head -1); grep -q "^$K $sha accepted" $S/research/reviewed.txt || { echo "NOT ACCEPTED at $sha"; exit 1; }
tail -1 $N/logs/land_check.log | grep -qx "KIT_${K}_GATES_PASS" || { echo "no GATES_PASS"; exit 1; }
diff -rq $S/codex_review/kits/$K $N | sed "s#$S##g" | cut -c1-110 | grep -v "logs"
[ -d $S/codex_review/kits/$K ] && mv $S/codex_review/kits/$K $S/x_ungated_${K}_$(date +%H%M%S); cp -r $N $S/codex_review/kits/$K; echo "sha $sha gated $(cat $N/logs/GATED_AT.txt)"
timeout 400 bash $S/research/store.sh $K "${@:2}" > $S/research/store_$K.out 2>&1; tail -2 $S/research/store_$K.out | cut -c1-170; grep -n "NOT STORED\|REFUSED\|^STOP" $S/research/store_$K.out | head
