S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$L/r/C_SUMMONER_1; . $L/e.sh; cd $S/wt_cb2_h; python3 $K/unit.py; U=${1:-$K/u/unit.cpp}
export FABLE_ROOT=$S/wt_cb2_h; nice -n 19 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $U $K/u/unit.obj -I$K/inc -I$S/wt_cb2_h/rebuild/include > $K/u/cc.log 2>&1; [ -f $K/u/unit.obj ] || { grep -i "error" $K/u/cc.log | head -20 | cut -c1-300; exit 1; }
: > $K/u/eq.txt; while IFS=$'\t' read -r a r; do echo "== $a $r" >> $K/u/eq.txt; python3 $L/tools/eqretail.py $K/u/unit.obj $a "$r" >> $K/u/eq.txt 2>&1; done < $K/FUN.tsv
