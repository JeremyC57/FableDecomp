# p5now.sh KIT ROW.. : after a change of NOHOME_BOOK.tsv only: the whole pre-check again on the current head, then gate step 5 (pk6.py) for the rows named (the list only gets lines, so no other row can change to a stop). -> bk_KIT.out
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh; K=$1; shift; exec 9> $L/W.lock; flock 9; exec 8> $L/heavy.lock; flock 8
cd $W; git checkout -q -- . ; git clean -fdq rebuild tools ghidra_out; git checkout -q --detach origin/FullDecomp-C; echo "== pre-check and step 5 of $K at $(git log -1 --format=%h) $(date +%T)" >> $L/bk_$K.out
X=$KITS/$K; OB=$L/w_$K/$K/_work/obj; OUT=$L/run_$K; D=$W/rebuild/candidates/manual/naming/link_first/agents/C/kits/$K
mkdir -p $(dirname $D); cp -r $X $D; rm -rf $D/_work; mkdir -p $D/logs
LAND_PRE=1 nice -n 10 bash $D/land_check.sh $OUT > $L/$K.precheck.log 2>&1; tail -1 $L/$K.precheck.log >> $L/bk_$K.out; sed "s#$S#\$S#g" $L/$K.precheck.log > $X/logs/precheck.log; mkdir -p $OUT/own_head
for a in "$@"; do mkdir -p $OUT/lv/${a:0:2}/${a:2:2}/$a; cp $OB/$a.new.obj $OUT/lv/${a:0:2}/${a:2:2}/$a/$a.obj; cp $OB/$a.head.obj $OUT/own_head/$a.obj; done
python3 $L/tools/pk6.py $D $OUT "$@" >> $L/bk_$K.out 2>&1 && grep -q PRECHECK_PASS $L/$K.precheck.log && echo "PRE6 OK $K (pre-check and step 5 again) $(date +%T)" >> $L/bk_$K.out || echo "PRE6 STOP $K $(date +%T)" >> $L/bk_$K.out
git checkout -q -- . ; git clean -fdq rebuild tools ghidra_out
