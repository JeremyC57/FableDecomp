#!/bin/bash
# store.sh KIT: check a gated, accepted kit, run A's hand-over script as a trial, and only then commit and push it (agents/C/kits, HELD.tsv line). Any stop leaves the branch as it was.
S=/tmp/claude-0/s/912842151751/scratchpad; W=$S/wt_coord; export S; N=${1:?}; K=$S/codex_review/kits/$N; L=rebuild/candidates/manual/naming/link_first/agents/C; cd $W || exit 1; git fetch -q origin FullDecomp-C; git merge -q --ff-only FETCH_HEAD
cut -f1 $L/SHIPPED.tsv | grep -qx "$N" && [ "$STORE_AGAIN_OK" != 1 ] && { echo "NOT STORED: a kit named $N has landed or is queued already (SHIPPED.tsv): take a free name"; exit 1; }
grep -qE 'Queue subject: *.?(land|tools|fix|docs|hygiene): ' $K/README.md || { echo 'NOT STORED: the Queue subject of the README does not begin with land: '; exit 1; }
sha=$(KITS=$S/codex_review/kits bash $S/lanes/CB1/t/stagesha.sh $N | head -1); grep -q "^$N $sha accepted" $S/research/reviewed.txt || { echo "NOT ACCEPTED at $sha"; exit 1; }
E=$S/research/rd_$N/exe.out; r=$(grep -c . $K/rows.txt); grep -q "^EXE $N rows $r equal to Fable.exe $r other bytes 0 other target 0$" $E 2>/dev/null && grep -q "^rc 0 stage $sha$" $E || { echo "NOT STORED: research/exekit.sh $N does not show every row of stage $sha equal to Fable.exe"; exit 1; }   # owner, 2026-12-28: compare with retail, not with our own code (a kit without rows: exekit.sh too)
G=$(grep -oE '[0-9a-f]{10,40}' $K/logs/GATED_AT.txt | head -1 | cut -c1-10); [ -n "$G" ] && sed -i "s/GATEDSHA/$G/g" $K/README.md   # the gated commit goes into the README (not part of the sha)
timeout 420 bash $S/research/stagecheck.sh $N 400 > $S/research/sc_$N.txt 2>&1; grep -E "NEW" $S/research/sc_$N.txt | cut -c1-220; grep -q "^COPIES DIFFERENT, NEW 0$" $S/research/sc_$N.txt || [ "$FORCE_NEWDIFF_READ" = 1 ] || { echo "NOT STORED: copies on the present head differ (or the check did not finish)"; exit 1; }
python3 $S/research/inflight.py; bash $S/research/preship.sh $N > $S/research/ps_$N.txt 2>&1; tail -14 $S/research/ps_$N.txt; grep -q "^STOP" $S/research/ps_$N.txt && [ "$FORCE_STOP_READ" != 1 ] && { echo "NOT STORED: STOP line"; exit 1; }; python3 $S/research/shipkit.py $N "${@:2}" || exit 1
python3 $S/research/selreadme.py $K | tee /dev/stderr | grep -q STOP && { echo "NOT STORED: the README does not name a home whose selection changes"; exit 1; }   # 2026-12-26: 0x00457F73 and 0x0046A130 went from pick-any to strong unseen
undo() { rm -rf "$L/kits/$N"; git checkout -q -- "$L/kits/$N" 2>/dev/null; }   # the copy just made; an older stored version comes back from git
rm -rf "$L/kits/$N"; cp -r $K $L/kits/
bash $S/lfc/ship_c.sh $N dry > $S/research/dry_$N.txt 2>&1; rc=$?; grep -vE "^--- hdr" $S/research/dry_$N.txt | tail -8 | cut -c1-220; echo "dry rc $rc"
[ $rc = 0 ] || { undo; echo "NOT STORED: trial hand-over stopped"; exit 1; }
n=$(( $(tail -n +2 $L/state/HELD.tsv | wc -l) + 1 ))
grep -qF "$(printf "\t%s\t" $N)$(grep -c . $K/rows.txt)" $L/state/HELD.tsv && grep -qF ${sha:0:10} $L/state/HELD.tsv || printf '%s\t%s\t%s\t%s\t%s\tKIT_%s_'$(tail -1 $K/logs/land_check.log | grep -oE 'GATES_PASS|BUILDER_PASS')'\tagents/C/kits/%s\tnothing\n' $n $N "$(grep -c . $K/rows.txt)" ${sha:0:10} "$(grep -oE '[0-9a-f]{10,40}' $K/logs/GATED_AT.txt | head -1 | cut -c1-10)" $N $N >> $L/state/HELD.tsv
bash $S/research/cpush.sh "land: kit $N stored for the queue: $(head -1 $K/README.md | sed 's/^# *//' | cut -c1-120)"
