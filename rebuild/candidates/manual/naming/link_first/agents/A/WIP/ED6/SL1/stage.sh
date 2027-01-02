# stage.sh KIT N : test stages from the built kit (w/SL1/bN new objects, bNh head objects), tests_run.txt and tests_head.txt for OWNLIST own_N.txt
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; . $S/keep/ED6/J/env.sh; cd $N; export N W KEEP; k=$1; n=$2; K=$S/codex_review/kits/$k; B=w/SL1/b$n; H=w/SL1/b${n}h; O=$K/_work/obj; [ -d $O ] || O=$S/lanes/ED2/work_$k/obj
mkdir -p $B/on $H/on $B/rebuild $H/rebuild; cp -r $K/stage/rebuild/tests $B/rebuild/; cp -r $K/stage/rebuild/tests $H/rebuild/; R=$(cut -d' ' -f1 w/SL1/own_$n.txt)
for a in $R; do cp $O/$a.new.obj $B/on/$a.obj; cp $O/$a.head.obj $H/on/$a.obj; done; D=w/UN/$k; bash w/T14/t.sh $B $R > $D/tests_run.txt 2>&1; bash w/T14/t.sh $H $R > $D/tests_head.txt 2>&1; tail -1 $D/tests_run.txt; tail -1 $D/tests_head.txt
bash w/SL1/built.sh $k $R; cat $D/copies.txt | cut -c1-200
bash w/SL1/mutrun.sh $B w/SL1/own_$n.txt w/SL1/mut_b$n.log; $PY w/SL1/mutsum.py $B w/SL1/own_$n.txt $k $3
