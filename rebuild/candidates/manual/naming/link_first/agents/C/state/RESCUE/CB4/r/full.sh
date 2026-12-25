# full.sh KIT TAG GROUPTEXT : trial, inputs, pretest, build, pre-check
L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4; K=$1; X=$2; rm -f $L/r/$X.log $L/r/$X.pt.log
OV=$(cd /tmp/claude-0/s/912842151751/scratchpad/wt_cb4_t && python3 /tmp/claude-0/s/912842151751/scratchpad/research/overlap.py | grep " + " | grep "CB4:$K \|CB4:$K$"); [ -n "$OV" ] && { echo "OVERLAP $K"; echo "$OV"; } | tee $L/$K.overlap.txt
( bash $L/tools/rk1.sh $K $L/in/$K/rows.txt $L/r/$K.w > $L/r/$X.log 2>&1 ) & bash $L/tools/rkall.sh $K $X.log > $L/r/${X}all.log 2>&1; wait
rm -rf $L/r/$K/o_head $L/r/$K/o_new
bash $L/r/k2fin.sh $K $X; rm -rf $L/ktroot $L/r/$K/cmp $L/nv/hg_$K
[ -s $L/in/$K/KIT.tsv ] || { echo "NO KIT.tsv $K"; exit 1; }
( source $L/cb.sh; export S W LT FABLE_EXE; W=$S/wt_cb4_t nice -n 10 python3 $S/research/copies_before.py $L/in/$K/HAND.tsv $L/in/$K/rows.txt $L/cbf_$K all > $L/$K.before.txt 2>&1; rm -rf $L/cbf_$K; tail -3 $L/$K.before.txt | cut -c1-250 )
nice -n 10 bash $L/r/residpre.sh $K
[ -z "$3" ] || bash $L/tools/bp.sh $K $X.pt.log "$3"; tail -5 $L/$K.pb.log | cut -c1-300
