# uh.sh KIT FILE HOME REGEX : compiles FILE (a unit variant) and lists the functions of FUN.tsv that are not equal, and the copy HOME
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$L/r/$1; . $L/e_g.sh; export FABLE_EXE; cd $S/wt_cb2_h; o=${2%.cpp}.obj; rm -f "$o"
FABLE_ROOT=$S/wt_cb2_h FABLE_HDR_OVERLAY=$K/inc nice -n 19 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $2 $o -I$K/inc -I$S/wt_cb2_h/rebuild/include $XFL 2>&1 | grep error | cut -c1-220 | head -4
while IFS=$'\t' read -r a r; do x=$(python3 $L/tools/eqretail.py $o $a "$r" 2>/dev/null); x=${x%%$'\n'*}; case "$x" in *" EQ "*) ;; *) echo "NOT $a ${x:0:120}";; esac; done < $K/FUN.tsv
x=$(python3 $L/tools/eqretail.py $o $3 "$4"); echo "COPY ${x:0:160}"
