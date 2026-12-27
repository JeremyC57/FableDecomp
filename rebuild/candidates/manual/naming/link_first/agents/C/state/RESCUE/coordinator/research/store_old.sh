#!/bin/bash
# store.sh KIT ROWS: pre-check a gated, accepted kit and store it under agents/C/kits (HELD.tsv line), commit and push from wt_coord
S=/tmp/claude-0/s/912842151751/scratchpad; W=$S/wt_coord; export S; N=$1; K=$S/codex_review/kits/$N; L=rebuild/candidates/manual/naming/link_first/agents/C; cd $W; git fetch -q origin FullDecomp-C; git merge -q --ff-only FETCH_HEAD
sha=$(KITS=$S/codex_review/kits bash $S/lanes/CB1/t/stagesha.sh $N | head -1); grep -q "^$N $sha accepted" $S/research/reviewed.txt || { echo "NOT ACCEPTED at $sha"; exit 1; }
python3 $S/research/inflight.py; bash $S/research/preship.sh $N > $S/research/ps_$N.txt 2>&1; tail -14 $S/research/ps_$N.txt; grep -q "^STOP" $S/research/ps_$N.txt && [ "$FORCE_STOP_READ" != 1 ] && { echo "NOT STORED: STOP line"; exit 1; }; python3 $S/research/shipkit.py $N || exit 1
rm -rf $L/kits/$N; cp -r $K $L/kits/; n=$(( $(tail -n +2 $L/state/HELD.tsv | wc -l) + 1 ))
printf '%s\t%s\t%s\t%s\t%s\tKIT_%s_GATES_PASS\tagents/C/kits/%s\tnothing\n' $n $N "$(grep -c . $K/rows.txt)" ${sha:0:10} "$(grep -oE '[0-9a-f]{10,40}' $K/logs/GATED_AT.txt | head -1 | cut -c1-10)" $N $N >> $L/state/HELD.tsv
bash $S/research/cpush.sh "land: kit $N stored for the queue: $(head -1 $K/README.md | sed 's/^# *//' | cut -c1-120)"
bash $S/lfc/ship_c.sh $N dry 2>&1 | grep -vE "^--- hdr" | tail -8 | cut -c1-220; echo "dry rc ${PIPESTATUS[0]}"
