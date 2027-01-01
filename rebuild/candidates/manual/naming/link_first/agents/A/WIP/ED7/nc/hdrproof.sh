S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED7.env; cd $W; N=$L/nc; rm -rf $N/oldinc; mkdir -p $N/oldinc; git archive HEAD rebuild/include | tar -x -C $N/oldinc
date +%T; nice -n 10 python3 tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/equiv_check.py $N/oldinc/rebuild/include rebuild/include $N/EQUIV.tsv 2>&1 | tail -3; date +%T
cut -f1 $N/EQUIV.tsv | sort -u | wc -l; echo HDREND
