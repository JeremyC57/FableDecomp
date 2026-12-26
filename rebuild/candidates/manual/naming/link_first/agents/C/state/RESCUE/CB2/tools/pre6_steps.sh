# pre6.sh KIT WORKDIR : pre-check, then gate steps 5 (no-home / differing copies) and 6b (strongdef_check.py) ahead of the full gate, on the objects that respell_batch.py built
# (WORKDIR/KIT/_work/obj/<row>.{head,new}.obj). Installs KITS/KIT in W, leaves W clean. CB2_ENV picks the worktree. Last line: PRE6 OK or PRE6 STOP.
source ${CB2_ENV:-/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh}; cd $W; K=$1; OB=$2/$K/_work/obj; X=$KITS/$K; OUT=$L/run_$K
D=$W/rebuild/candidates/manual/naming/link_first/agents/C/kits/$K; bad=0
git checkout -q -- . ; git clean -fdq rebuild tools ghidra_out; rm -rf $D; mkdir -p $(dirname $D); cp -r $X $D; rm -rf $D/_work; mkdir -p $D/logs
LAND_PRE=1 nice -n 10 bash $D/land_check.sh $OUT > $L/$K.precheck.log 2>&1; echo "steps 1 to 4: $(tail -1 $L/$K.precheck.log)"
# (DATUM_WITNESSES.tsv) the pre-check skips step 4w, which refreshes the witness hashes, and so its tracker reads such a row as open. When that is all the tracker stops for,
# the later steps run and 4w and 8 are run after them on the built objects (dw_trk.py); that result decides here, the full gate runs both itself.
dw=0; if [ -s $D/DATUM_WITNESSES.tsv ] && [ "$(tail -1 $L/$K.precheck.log)" = "CHAIN_STOP tracker" ]; then python3 $L/tools/dw_trk.py only $D $OUT && dw=1; fi
if [ $dw = 1 ] || grep -q PRECHECK_PASS $L/$K.precheck.log; then
 rows=$(grep -oE '^[0-9a-f]{8}' $D/SELF_SYMBOLS.tsv $D/OWNERS.tsv -h | sort -u); mkdir -p $OUT/own_head
 for a in $rows; do [ -f $OB/$a.new.obj ] || { echo "no object $a"; bad=1; continue; }; mkdir -p $OUT/lv/${a:0:2}/${a:2:2}/$a; cp $OB/$a.new.obj $OUT/lv/${a:0:2}/${a:2:2}/$a/$a.obj; [ -f $OB/$a.head.obj ] && cp $OB/$a.head.obj $OUT/own_head/$a.obj; done
# (main, 2026-12-24) gate step 3d ahead of the gate: landed objects outside the kit that still define or refer to a name the kit removes; the gate's own tool, unchanged
 [ -s $OUT/self_symbols_head.tsv ] || git show HEAD:rebuild/oracles/self_symbols.tsv > $OUT/self_symbols_head.tsv; git show HEAD:rebuild/oracles/reloc_bindings.tsv > $OUT/reloc_bindings_head.tsv
 ORPHAN_JOBS=1 nice -n 10 python3 $LT/coordinator/kit/orphan_check.py $K $OUT $OUT/self_symbols_head.tsv $OUT/reloc_bindings_head.tsv $rows > $OUT/ORPHAN.txt 2>&1 || bad=1
 echo "3d: $(tail -1 $OUT/ORPHAN.txt | cut -c1-200)"; grep -P '\t(ORPHAN|COMPILE_FAIL|booked, shape DIFFERENT)$' $OUT/ORPHANS.tsv | cut -c1-260 | head; rm -rf "${OUT:?}/orphan"
 nice -n 10 python3 $L/tools/pk6.py $D $OUT $rows || bad=1
 nice -n 10 python3 -I $LT/coordinator/kit/calltargets.py $D $OUT --exe "$FABLE_EXE" > $OUT/CALLTARGETS.txt 2>&1 || bad=1; grep '^BAD' $OUT/CALLTARGETS.txt | cut -c1-260 | head; echo "4c: $(tail -1 $OUT/CALLTARGETS.txt | cut -c1-200)"
 nice -n 10 python3 -I $LT/coordinator/kit/rowdata.py $D $OUT --exe "$FABLE_EXE" > $OUT/ROWDATA.txt 2>&1 || bad=1; grep -E '^(DIFFERS|NOT READ|NO OBJECT)' $OUT/ROWDATA.txt | cut -c1-260 | head; echo "4d: $(tail -1 $OUT/ROWDATA.txt | cut -c1-200)"
 # objects of landed rows outside the kit that an earlier pre6 of this kit made on the same base: taken over when the kit has no header (they do not depend on the kit then), never those of kit rows
 sc=$L/sdcache/${K}_$(git merge-base HEAD origin/FullDecomp-C | cut -c1-10); hd=$(cut -f1 $D/FILES.tsv | grep -c '^rebuild/include/'); mkdir -p $sc $OUT/sd
 b=$(git merge-base HEAD origin/FullDecomp-C | cut -c1-10); [ "$hd" = 0 ] && nice -n 10 bash $L/tools/sdfill.sh $K $b   # objects of an older base or of another kit of mine that did not change
 if [ "$hd" = 0 ]; then cp -n $sc/*.obj $OUT/sd/ 2>/dev/null; for a in $rows; do rm -f "${OUT:?}/sd/$a.obj"; done; fi
 CENSUS_CACHE=${CENSUS_CACHE:-$S/census/cache} nice -n 10 python3 $LT/coordinator/kit/strongdef_check.py $D $OUT $rows > $OUT/STRONGDEF.out 2>&1 || bad=1
 [ "$hd" = 0 ] && cp -n $OUT/sd/*.obj $sc/ 2>/dev/null
 grep -vE '^warning' $OUT/STRONGDEF.out | cut -c1-260 | tail -12
 grep -q "^strong-definition pre-check:.*, 0 clashes," $OUT/STRONGDEF.out || { echo "6b: the clash count is not 0"; bad=1; }   # BUILDER_BRIEF_2 point 10
 grep -q "^new-self check.*, 0 pre-existing outside copies" $OUT/STRONGDEF.out || { echo "6b: outside copies that differ are listed"; bad=1; }   # BUILDER_BRIEF_2 point 11
 # BUILDER_BRIEF_2 point 12: gate step 6 (class tables) on the built objects; tables that leave a row need their VT_GONE.tsv line
 rm -f $2/$K/VT_GONE.tsv; [ -f $X/VT_GONE.tsv ] && cp $X/VT_GONE.tsv $2/$K/; rm -f $2/$K/VT_ACCEPT.tsv; [ -f $X/VT_ACCEPT.tsv ] && { mkdir -p $2/$K/logs; cp $X/VT_ACCEPT.tsv $2/$K/; for vx in $X/logs/vt_*.expected; do [ -f "$vx" ] && cp "$vx" $2/$K/logs/; done; }; VTG_HEAD_BINDINGS=$OUT/reloc_bindings_head.tsv nice -n 10 bash $L/tools/step6.sh $2/$K check > $L/$K.step6.txt 2>&1 || bad=1
 grep -vE " (OK|BETTER)$" $L/$K.step6.txt | cut -c1-300 | head; echo "6: $(grep -cE " (OK|BETTER)$" $L/$K.step6.txt) rows pass, $(grep -c " STOP" $L/$K.step6.txt) stop$(grep -q " ACCEPTED by A" $L/$K.step6.txt && echo ", $(grep -c " ACCEPTED by A" $L/$K.step6.txt) accepted by A")"
 [ $dw = 0 ] || nice -n 10 python3 $L/tools/dw_trk.py run $D $OUT || bad=1
 nice -n 10 bash $L/tools/own7b.sh $D $OUT > $OUT/OWN7B.txt 2>&1 || bad=1; grep -v '^$' $OUT/OWN7B.txt | cut -c1-400 | tail -4
else bad=1; tail -5 $L/$K.precheck.log | cut -c1-300; fi
git checkout -q -- . ; git clean -fdq rebuild tools ghidra_out
[ $bad = 0 ] && echo "PRE6 OK $K $(date +%T)" || echo "PRE6 STOP $K $(date +%T)"
