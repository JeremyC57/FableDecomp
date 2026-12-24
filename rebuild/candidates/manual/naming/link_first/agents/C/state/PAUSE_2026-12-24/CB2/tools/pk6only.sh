# pk6only.sh KIT WORKDIR : gate step 5 again (pk6.py with the pk_all.py of the tree), kit installed on the newest origin/FullDecomp in W; objects from WORKDIR/KIT/_work/obj
source ${CB2_ENV:-/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh}; cd $W; K=$1; OB=$2/$K/_work/obj; X=$KITS/$K; OUT=$L/run_$K
D=$W/rebuild/candidates/manual/naming/link_first/agents/C/kits/$K
git checkout -q -- . ; git clean -fdq rebuild tools ghidra_out; git checkout -q --detach origin/FullDecomp-C; h=$(git log -1 --format=%h); rm -rf $D; mkdir -p $(dirname $D); cp -r $X $D
LAND_PRE=1 nice -n 10 bash $D/land_check.sh $OUT > $L/$K.precheck.log 2>&1; tail -1 $L/$K.precheck.log; sed "s#$S#\$S#g" $L/$K.precheck.log > $X/logs/precheck.log
rows=$(grep -oE '^[0-9a-f]{8}' $D/SELF_SYMBOLS.tsv $D/OWNERS.tsv -h | sort -u); mkdir -p $OUT/own_head
for a in $rows; do mkdir -p $OUT/lv/${a:0:2}/${a:2:2}/$a; cp $OB/$a.new.obj $OUT/lv/${a:0:2}/${a:2:2}/$a/$a.obj; cp $OB/$a.head.obj $OUT/own_head/$a.obj; done
nice -n 10 python3 $L/tools/pk6.py $D $OUT $rows && r=OK || r=STOP
git checkout -q -- . ; git clean -fdq rebuild tools ghidra_out; echo "PK6 $r $K at $h $(date +%T)"
