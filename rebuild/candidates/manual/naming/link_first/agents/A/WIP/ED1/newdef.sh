#!/bin/bash
# newdef.sh FOLDER [KIT] : before a build: which landed objects OUTSIDE the folder's rows define one of its new own names (the self lines of KIT.tsv). A hit is what the pre-check calls a clash or OUTSIDE_COPIES. Reads the shared orphan cache; rows it lacks are compiled.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED1.env; cd $W; export GATE_JOBS=1 ORPHAN_JOBS=1
F=$KEEP/$1; D=$L/newdef_$1; mkdir -p $D/kit $D/od
t=$(ls $F/${2:-E1_$1}.tsv 2>/dev/null || ls $F/E1_*.tsv | head -1); cp $F/rows.txt $D/kit/rows.txt
awk -F'\t' '$3=="self"{print $6}' $t | sort -u > $D/sym.txt; echo "$(wc -l < $D/sym.txt) new selves"
[ -s $D/sym.txt ] || exit 0
timeout 3000 nice -n 10 python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/orphan_check.py --symbols $D/sym.txt $D/kit $D/od - - $(cat $F/rows.txt) > $D/log 2>&1; echo "rc $?"; tail -2 $D/log | cut -c1-200
awk -F'\t' '$3=="defines"{print $2"\t"$1}' $D/od/ORPHANS.tsv
