#!/bin/bash
# orph3d.sh KIT : gate step 3d's proof (kit/orphan_check.py) on wt_ed2 with the kit's edits standing and the kit's tables written by the gate's own step 3. rebuild/oracles is put back.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED2.env; cd $W; K=$1; KD=${KITDIR:-$KITS/$K}; O=$L/o3_$K; mkdir -p $O; B=rebuild/oracles/reloc_bindings.tsv; NH=rebuild/oracles/nohome_copies.tsv; TB=$L/kit_$K/extra/TABLE_CHANGES.tsv; [ -f $TB ] || TB=$KD/TABLE_CHANGES.tsv
source $S/wine/env.sh > /dev/null; export S FABLE_ROOT=$W WINEPREFIX=$S/wine/prefix FABLE_VC71_VS2003=$S/wine/vc71rtm_vs2003
git show HEAD:rebuild/oracles/self_symbols.tsv > $O/self_symbols_head.tsv; git show HEAD:$B > $O/reloc_bindings_head.tsv
# the table steps of the gate itself (land_check.sh, step 3 up to 3n: TABLE_CHANGES, SELF_SYMBOLS, drops, DESCRIPTIVE, NOHOME_BOOK), so that the tree's tables are those that the gate's step 3d reads (before 2027-01-02 only deleted
# bindings were taken out, and an old self that a kit respells was not seen: C_NAMES2_1, 0x0041C260)
LCK=tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.sh; sed -n '/^step 3$/,/^# (B_PRIMHANDLE_4, 2026-12-23) names bound/p' $LCK | grep -v "LABELS.tsv" > $O/step3.sh; [ $(grep -c . $O/step3.sh) -gt 60 ] || { echo "orphan_check rc 9: step 3 not found in land_check.sh"; exit 1; }
( stop() { echo "STOP $*"; exit 1; }; step() { :; }; NR=$KD; L=$O; KIT=$K; LT=tools/decomp_pipeline/linux_lane/lane_tools; LC=$LT/coordinator; KT=$LC/kit; C32=$LC/c32; cp $KD/rows.txt $O/rows.txt; source $O/step3.sh ) > $O/step3.log 2>&1 || { echo "orphan_check rc 9: table steps"; tail -3 $O/step3.log; git checkout -q -- rebuild/oracles; exit 1; }
grep -h "table lines\|lines added\|misses" $O/step3.log | cut -c1-200
nice -n 10 python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/orphan_check.py $KD $O $O/self_symbols_head.tsv $O/reloc_bindings_head.tsv $(cat $KD/rows.txt | tr -d '\r') $(awk -F'\t' 'NR>1&&$1!=""{print $1}' $KD/OWNERS.tsv | tr '\n' ' ') > $O/run.log 2>&1; echo "orphan_check rc $?"; tail -3 $O/run.log | cut -c1-250; cat $O/ORPHANS.tsv | cut -c1-200 | head -8
git checkout -q -- rebuild/oracles; git status --porcelain -- rebuild/oracles
