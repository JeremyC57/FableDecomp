#!/bin/bash
# gate6.sh KIT [KITFOLDER] : gate step 6 (class tables) before a build, for every row whose object holds a ??_7 (thin and unwind rows too), on the packed kit (main, 2026-12-31, after C_ONE_11 stopped there in its build).
# The code is the gate's own: the lines between "export VTG_HEAD_BINDINGS" and the "vtgate2: .. objects" lines are cut out of land_check.sh of the head as they stand. Tree: HEAD by links, the tables of step3b.sh
# (HEAD's with the kit's TABLE_CHANGES.tsv applied). Objects: r/KIT/cc/new, beside them HEAD's from r/KIT/cc/head. Ends "GATE6 KIT rows n with a table n not OK n STOPS n".
S=/tmp/claude-0/s/912842151751/scratchpad; B=$S/lanes/CB2; KIT=$1; NR=$(cd "${2:-$S/codex_review/kits/$KIT}" && pwd); C=$S/wt_coord; O=$B/tmp/g6/$KIT; T=$O/tree; R=$B/r/$KIT; renice -n 19 $$ > /dev/null
rm -rf "${B:?}/tmp/g6/${KIT:?}"; mkdir -p $T/rebuild/oracles $O/out/lv $O/out/own_head
bash $S/swarm/names1/step3b.sh $NR > $O/step3b.txt 2>&1; tail -1 $O/step3b.txt; grep -q "^STEP3B ok" $O/step3b.txt || { echo "GATE6 $KIT STOP: no step3b tree"; exit 1; }
for x in $C/* ; do b=$(basename $x); [ $b = rebuild ] || ln -s $x $T/$b; done; for x in $C/rebuild/*; do b=$(basename $x); [ $b = oracles ] || ln -s $x $T/rebuild/$b; done
for x in $C/rebuild/oracles/*; do ln -s $x $T/rebuild/oracles/; done
for f in reloc_bindings self_symbols library_signatures; do rm $T/rebuild/oracles/$f.tsv; cp $S/tmp1/n1_step3b/rebuild/oracles/$f.tsv $T/rebuild/oracles/; done
echo "tables with the kit's lines: $(diff $C/rebuild/oracles/reloc_bindings.tsv $T/rebuild/oracles/reloc_bindings.tsv | grep -c '^[<>]') lines differ from HEAD"
rows=$(grep . $NR/ROWS.txt | tr '\n' ' '); owners=$(awk -F'\t' 'NR>1 && $1!=""{print $1}' $NR/OWNERS.tsv 2>/dev/null | tr '\n' ' ')
for a in $rows $owners; do mkdir -p $O/out/lv/${a:0:2}/${a:2:2}/$a; [ -f $R/cc/new/$a.obj ] && cp $R/cc/new/$a.obj $O/out/lv/${a:0:2}/${a:2:2}/$a/ || echo "GATE6 no new object $a"; [ -f $R/cc/head/$a.obj ] && cp $R/cc/head/$a.obj $O/out/own_head/ || echo "GATE6 no HEAD object $a"; done | tee $O/miss.txt
python3 - $C/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.sh > $O/block.sh <<'P'
import sys
t=open(sys.argv[1]).read(); i=t.index('export VTG_HEAD_BINDINGS=$L/reloc_bindings_head.tsv'); j=t.index('echo "vtgate2: $(cat $L/vt_*.txt',i); print(t[i:j])
P
. $B/e_g.sh; S=/tmp/claude-0/s/912842151751/scratchpad; B=$S/lanes/CB2; cd $T; export W=$T FABLE_ROOT=$T FABLE_REPO=$T FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe" PYTHONDONTWRITEBYTECODE=1; L=$O/out; LT=tools/decomp_pipeline/linux_lane/lane_tools; LC=$LT/coordinator
git -C $C show HEAD:rebuild/oracles/reloc_bindings.tsv > $L/reloc_bindings_head.tsv; n=0
stop() { echo "GATE6 STOP $*"; echo "$*" >> $O/stops.txt; }; : > $O/stops.txt; plan() { return 1; }   # a stop is collected here, so that all of them are seen in one run
source $O/block.sh
echo "GATE6 $KIT rows $(echo $rows $owners | wc -w) with a table $(grep -c . $L/VT.txt) not OK $(grep -vc 'GATE2 OK' $L/VT.txt) STOPS $(( $(grep -c . $O/stops.txt) + $(grep -c . $O/miss.txt) ))"
[ ! -s $O/stops.txt ] && [ ! -s $O/miss.txt ]
