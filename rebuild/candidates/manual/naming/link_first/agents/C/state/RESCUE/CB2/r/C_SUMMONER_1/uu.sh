S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$L/r/C_SUMMONER_1; . $L/e.sh; cd $S/wt_cb2_h; python3 $K/unit.py; U=${1:-$K/u/unit.cpp}
export FABLE_ROOT=$S/wt_cb2_h; nice -n 19 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $U $K/u/upd.obj -I$K/inc -I$S/wt_cb2_h/rebuild/include > $K/u/ccu.log 2>&1; [ -f $K/u/upd.obj ] || { grep -i "error" $K/u/ccu.log | head -20 | cut -c1-300; exit 1; }
: > $K/u/equ.txt; while IFS=$'\t' read -r a r; do echo "== $a $r" >> $K/u/equ.txt; python3 $L/tools/eqretail.py $K/u/upd.obj $a "$r" >> $K/u/equ.txt 2>&1; done < $K/FUNU.tsv
