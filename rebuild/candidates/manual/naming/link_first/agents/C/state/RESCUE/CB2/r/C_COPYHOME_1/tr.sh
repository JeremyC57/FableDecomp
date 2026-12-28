# tr.sh OUT SRC FLAGS.. : 00804020 variant with these flags: own function + all copies of the kit
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; R=$L/r/C_COPYHOME_1; o=$1; s=$2; shift 2; . $L/e.sh; cd $S/wt_cb2_h; rm -f $R/v/$o.obj; export S=/tmp/claude-0/s/912842151751/scratchpad L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2
timeout 100 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $R/v/$s.cpp $R/v/$o.obj "$@" -I$PWD/rebuild/include </dev/null 2>&1 | grep -v "^rc=0\|warn" | head -5
echo "$o [$*] own $(bash $R/own.sh 00804020 $o '^\?UpdateTargetList@' 99999 | grep -c '^[<>]') bind3 $(bash $L/tools/fdiff.sh $R/v/$o.obj '__find_if@.*CFilter_Bind3' 00807c30 | grep -c '^[<>]')"
