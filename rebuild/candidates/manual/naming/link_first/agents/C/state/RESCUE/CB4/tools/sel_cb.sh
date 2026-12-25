# sel.sh KIT: the gate's SELECTION_CHANGE report (step 7d) on the built objects, before the gate
source ${ENVF:-/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/cb.sh}; cd $W; K=$1; O=$L/b/$K/_work/obj; KT=$LT/coordinator/kit; M=$L/b/$K/_work/sel.tsv
tail -n +2 $KITS/$K/LEAFEQ.tsv | while IFS=$'\t' read -r a h n r; do [ -f $O/$a.head.obj ] && printf '%s\t%s\t%s\t%s\t%s\n' $a $O/$a.head.obj $O/$a.new.obj "$h" "$n"; done > $M
mkdir -p $L/hc; git show origin/FullDecomp-C:tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/home_change.py > $L/hc/home_change.py; PYTHONPATH=$KT:$(dirname $KT) python3 $L/hc/home_change.py --report $KITS/$K $M; echo "SELREPORT $K $(wc -l < $M) rows"
