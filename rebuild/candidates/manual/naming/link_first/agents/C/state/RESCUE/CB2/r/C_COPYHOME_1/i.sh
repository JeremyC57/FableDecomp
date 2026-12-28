# i.sh NAME [flags] : isolated instantiation file v/NAME.cpp, the four copies
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; R=$L/r/C_COPYHOME_1; . $L/e.sh; cd $S/wt_cb2_h; o=$1; shift
python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $R/v/$o.cpp $R/v/$o.obj "$@" -I$R/inc -I$PWD/rebuild/include </dev/null 2>&1 | grep -v "^rc=0" | head -5
while read p a; do echo "$o $* $a $(bash $L/tools/fdiff.sh $R/v/$o.obj "$p" $a | grep '^[<>]' | grep -vE 'dword ptr \[(0|0x[0-9a-f]{7})\]|, 0x1[0-9a-f]{6}$|push 0$|, 0$' | wc -l)"; done <<'P'
remove_copy_if.*IsStealable 00809d60
__find_if.*IsStealable 00809f80
remove_copy_if.*IsTargetableBehind 0080a850
__find_if.*IsTargetableBehind 0080a910
P
