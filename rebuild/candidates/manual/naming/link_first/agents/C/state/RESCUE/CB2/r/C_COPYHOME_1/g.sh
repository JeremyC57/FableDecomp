# g.sh OUT DEFINES... : 00804020 with more defines; own function against HEAD's own object and the five copies against Fable.exe (number of differing lines)
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; R=$L/r/C_COPYHOME_1; o=$1; shift; . $L/e.sh; cd $S/wt_cb2_h
if [ ! -f $R/v/$o.cpp ]; then f=$(grep "_00804020.cpp$" $L/r/files.txt); d=""; for x in "$@"; do d="$d#define FABLE_RETAIL_$x\n"; done; sed "0,/^#define FABLE_RETAIL_MAP_VALIDATE/s//${d}#define FABLE_RETAIL_MAP_VALIDATE/" $f > $R/v/$o.cpp; fi
bash $R/cc1.sh 00804020 $R/v/$o.cpp $o; [ -f $R/v/$o.obj ] || exit
echo "$o own $(bash $R/own.sh 00804020 $o '^\?UpdateTargetList@' 9999 | grep -c '^[<>]')"
while read p a; do echo "$a $(bash $L/tools/fdiff.sh $R/v/$o.obj "$p" $a | grep '^[<>]' | grep -vE 'dword ptr \[(0|0x[0-9a-f]{7})\]|, 0x1[0-9a-f]{6}$|push 0$|, 0$' | wc -l)"; done <<'P'
GetAllThingsInRoughArea 00809a70
remove_copy_if.*IsStealable 00809d60
__find_if.*IsStealable 00809f80
remove_copy_if.*IsTargetableBehind 0080a850
__find_if.*IsTargetableBehind 0080a910
__find_if@.*VCTargetPointIsNotEnemyOfThing 00807f20
remove_copy_if@.*VCTargetPointIsNotEnemyOfThing 00807b70
__find_if@.*CFilter_Bind3 00807c30
P
