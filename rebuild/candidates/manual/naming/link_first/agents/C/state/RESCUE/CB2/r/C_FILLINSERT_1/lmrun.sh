S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; R=$L/r/C_FILLINSERT_1; . $L/e.sh; cd $S/wt_cb2_h
for f in $R/v/lm/${1:-*}.cpp; do b=$(basename $f .cpp); a=${b%%.*}; sym=$(grep -m1 "Leaf:" $R/e/$a.cpp | sed 's/.*Leaf: //' | tr -d '\r'); rm -f $R/v/lm/$b.obj
o=$(python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $f $R/v/lm/$b.obj $2 -I$R/inc -I$PWD/rebuild/include </dev/null 2>&1); [ -f $R/v/lm/$b.obj ] || { echo "$b COMPILE $(echo "$o" | grep -m2 error | cut -c1-260)"; continue; }
echo "$b $(bash $L/tools/fdiff.sh $R/v/lm/$b.obj "$(python3 -c "import re,sys;print(re.escape(sys.argv[1]))" "$sym")" $a 2>&1 | tail -1 | cut -c1-160)"; done
