L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4; K=${1:-C_R3PLAIN_2}; X=${2:-k2}; while ! grep -q "^ALL" $L/r/$X.log; do sleep 2; done
source $L/cb.sh; exec 8> $L/heavy.lock; flock 8
nice -n 10 python3 $L/tools/handgen.py $K > $L/r/$X.hg.log 2>&1; tail -1 $L/r/$X.hg.log
python3 $L/tools/anonfix.py $K; python3 $L/tools/recs2.py $K > $L/r/$X.rec.log 2>&1; tail -2 $L/r/$X.rec.log | cut -c1-300
python3 $L/tools/mkdesc.py $K $L/r/$K | cut -c1-300; python3 $L/tools/hp.py $K 2>&1 | tail -3 | cut -c1-300
cd $S/wt_cb4_t; bash $L/tools/pretest.sh $K > $L/r/$X.pt.log 2>&1; echo PTDONE >> $L/r/$X.pt.log; tail -3 $L/r/$X.pt.log | cut -c1-300
