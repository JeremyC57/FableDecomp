# pre6.sh KIT WORKDIR : pre-check, then gate steps 5 (no-home / differing copies) and 6b (strongdef_check.py) ahead of the full gate, on the objects that respell_batch.py built
# (WORKDIR/KIT/_work/obj/<row>.{head,new}.obj). Installs KITS/KIT in W, leaves W clean. CB2_ENV picks the worktree. Last line: PRE6 OK or PRE6 STOP.
source ${CB2_ENV:-/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh}; cd $W; K=$1; OB=$2/$K/_work/obj; X=$KITS/$K; OUT=$L/run_$K
D=$W/rebuild/candidates/manual/naming/link_first/agents/C/kits/$K; bad=0
git checkout -q -- . ; git clean -fdq rebuild tools ghidra_out; rm -rf $D; mkdir -p $(dirname $D); cp -r $X $D; rm -rf $D/_work; mkdir -p $D/logs
LAND_PRE=1 nice -n 10 bash $D/land_check.sh $OUT > $L/$K.precheck.log 2>&1; tail -1 $L/$K.precheck.log; sed "s#$S#\$S#g" $L/$K.precheck.log > $X/logs/precheck.log
# (DATUM_WITNESSES.tsv) the pre-check skips step 4w, which refreshes the witness hashes, and so its tracker reads such a row as open. When that is all the tracker stops for,
# the later steps run and 4w and 8 are run after them on the built objects (dw_trk.py); that result decides here, the full gate runs both itself.
dw=0; if [ -s $D/DATUM_WITNESSES.tsv ] && [ "$(tail -1 $L/$K.precheck.log)" = "CHAIN_STOP tracker" ]; then python3 $L/tools/dw_trk.py only $D $OUT && dw=1; fi
if [ $dw = 1 ] || grep -q PRECHECK_PASS $L/$K.precheck.log; then
 rows=$(grep -oE '^[0-9a-f]{8}' $D/SELF_SYMBOLS.tsv $D/OWNERS.tsv -h | sort -u); mkdir -p $OUT/own_head
 for a in $rows; do [ -f $OB/$a.new.obj ] || { echo "no object $a"; bad=1; continue; }; mkdir -p $OUT/lv/${a:0:2}/${a:2:2}/$a; cp $OB/$a.new.obj $OUT/lv/${a:0:2}/${a:2:2}/$a/$a.obj; [ -f $OB/$a.head.obj ] && cp $OB/$a.head.obj $OUT/own_head/$a.obj; done
 nice -n 10 python3 $L/tools/pk6.py $D $OUT $rows || bad=1
 nice -n 10 python3 -I $LT/coordinator/kit/calltargets.py $D $OUT --exe "$FABLE_EXE" > $OUT/CALLTARGETS.txt 2>&1 || bad=1; grep '^BAD' $OUT/CALLTARGETS.txt | cut -c1-260 | head; echo "4c: $(tail -1 $OUT/CALLTARGETS.txt | cut -c1-200)"
 nice -n 10 python3 -I $LT/coordinator/kit/rowdata.py $D $OUT --exe "$FABLE_EXE" > $OUT/ROWDATA.txt 2>&1 || bad=1; grep -E '^(DIFFERS|NOT READ|NO OBJECT)' $OUT/ROWDATA.txt | cut -c1-260 | head; echo "4d: $(tail -1 $OUT/ROWDATA.txt | cut -c1-200)"
 # objects of landed rows outside the kit that an earlier pre6 of this kit made on the same base: taken over when the kit has no header (they do not depend on the kit then), never those of kit rows
 sc=$L/sdcache/${K}_$(git merge-base HEAD origin/FullDecomp-C | cut -c1-10); hd=$(cut -f1 $D/FILES.tsv | grep -c '^rebuild/include/'); mkdir -p $sc $OUT/sd
 b=$(git merge-base HEAD origin/FullDecomp-C | cut -c1-10); o=$(ls -dt $L/sdcache/${K}_* 2>/dev/null | grep -v "_$b\$" | head -1); [ "$hd" = 0 ] && [ -z "$(ls $sc | head -1)" ] && [ -n "$o" ] && python3 $L/tools/sdcarry.py $K $o ${o##*_} $b | cut -c1-200   # objects of an older base that did not change
 if [ "$hd" = 0 ]; then cp -n $sc/*.obj $OUT/sd/ 2>/dev/null; for a in $rows; do rm -f "${OUT:?}/sd/$a.obj"; done; fi
 CENSUS_CACHE=${CENSUS_CACHE:-$S/census/cache} nice -n 10 python3 $LT/coordinator/kit/strongdef_check.py $D $OUT $rows > $OUT/STRONGDEF.out 2>&1 || bad=1
 [ "$hd" = 0 ] && cp -n $OUT/sd/*.obj $sc/ 2>/dev/null
 grep -vE '^warning' $OUT/STRONGDEF.out | cut -c1-260 | tail -12
 [ $dw = 0 ] || nice -n 10 python3 $L/tools/dw_trk.py run $D $OUT || bad=1
 nice -n 10 bash $L/tools/own7b.sh $D $OUT > $OUT/OWN7B.txt 2>&1 || bad=1; grep -v '^$' $OUT/OWN7B.txt | cut -c1-400 | tail -4
else bad=1; tail -5 $L/$K.precheck.log | cut -c1-300; fi
git checkout -q -- . ; git clean -fdq rebuild tools ghidra_out
[ $bad = 0 ] && echo "PRE6 OK $K $(date +%T)" || echo "PRE6 STOP $K $(date +%T)"
