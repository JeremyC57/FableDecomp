# chk1.sh KIT OUT nohdr: sh2/chkkit.sh of this kit with ONE pass of vtpre (HAND.tsv stands) and without sd6b.py on the older tree wt_gen; NOVT=1: objects as they are
# chkkit.sh KIT OUT(sh2/X): objects, HAND.tsv, tests, all checks before the build (checkh3.sh without its fixed names), clash and strongdef on the tip, header readers of OUT/*.h.diff
S=SCRATCH; L=$S/lanes/CB3; K=$1; O=$L/$2; mkdir -p $O; export S; rm -f $O/done $O/done3; k=$S/swarm/trial.sh
f() { bash $k timeout 1500 bash "$@"; }
[ -f $L/in/$K/HAND.tsv ] || printf 'owner\told\tnew\ttarget\n' > $L/in/$K/HAND.tsv
[ "$NOVT" = 1 ] || { rm -rf $L/nv/vtp/$K; f $L/tools/vtpre.sh $K > $O/vtpre.out 2>&1; }
python3 $L/hn/hand.py $K > $O/hand.out 2>&1; [ -f $L/in/$K/hand_fix.py ] && python3 $L/in/$K/hand_fix.py; awk -F'\t' 'NR>1&&$1==$4{print $1"\t"$3}' $L/in/$K/HAND.tsv > $O/names.tsv
f $L/tools/uckpre.sh $K > $O/uckpre.out 2>&1
f $L/d1/pt2.sh $K > $L/d1/pt_$K.log 2>&1
f $L/d1/chk.sh $K > $L/d1/chk_$K.out 2>&1
( source $L/ht.sh; cd $W; D=$L/d1/run_$K
nice -n 19 python3 $LT/coordinator/kit/local_models.py $L/ktroot/codex_review/kits/$K HEAD > $O/lm.out 2>&1
nice -n 19 python3 $D/slots.py $L/nv/vtp/$K/n > $O/slots.out 2>&1; nice -n 19 python3 $D/leaf.py > $O/leaf.out 2>&1
cat $L/nv/vtp/$K/n/*.vt > $L/d1/chk/$K.vtlog; python3 $S/lanes/CB1/t/slot0.py $L/d1/chk/$K.vtlog $L/in/$K/HAND.tsv > $O/slot0.out 2>&1
nice -n 19 python3 $L/d1/census.py $K > $O/census.out 2>&1; python3 $L/d1/hdrpol.py $K > $O/hdrpol.out 2>&1; python3 $L/d1/selall.py $K > $O/sel.out 2>&1; true
bash $L/sh2/calltgt.sh $K $L/nv/vtp/$K/n $L/nv/vtp/$K/h $L/in/$K/rows.txt $O/names.tsv > $O/calltgt.out 2>&1 )
( source $L/ht.sh; source $S/wine/env.sh; T=$S/wt_cb3_t; export S=SCRATCH W=$T FABLE_ROOT=$T FABLE_REPO=$T LT=$T/tools/decomp_pipeline/linux_lane/lane_tools ORPHAN_CACHE=$L/d1/orphan_cache; nice -n 19 python3 $L/hn/clash_t.py $K > $O/clash_t.out 2>&1; nice -n 19 python3 $L/hn/sd6b_t.py $K > $O/sd6b_t.out 2>&1; python3 $L/hn/callers.py $K > $O/callers.out 2>&1 )
echo CHECKSDONE > $O/done
[ "$3" = nohdr ] || for d in $O/*.h.diff; do h=$(basename $d .diff); echo "== $h"; f $L/tools/offcheck_ht.sh $d engine/$h; rm -rf $L/nv/off_$(basename $h .h)/new; done > $O/off.out 2>&1; echo ALL3 > $O/done3
