#!/bin/bash
# r3v/run.sh: rule 3 verification steps (ii)-(iv) for the 17 rule-3 pilot homes at HEAD of wt_census (after a census refresh).
# (ii) grades from LANDED_STATE; (iv) compile homes + every row referencing a home symbol (census cache), link w/o /FORCE:MULTIPLE, comdat_cmp each copy vs home.
set -e
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; V=$S/r3v; W=$S/wt_census
HOMES="004ab000 00814be0 00660848 00658301 004349e0 0056a860 0056a880 00639b70 0048da30 007331e0 004c7930 00548690 006cf900 006f90b0 006f90c0 007e0670 004aa8b0"
L=$S/census/out/census/LANDED_STATE.tsv
: > $V/homes.tsv; for a in $HOMES; do awk -F'\t' -v a=$a '$1==a{print $1"\t"$2"\t"$6}' $L >> $V/homes.tsv; done
cut -f3 $V/homes.tsv > $V/syms.txt
# callers: rows whose cache references a home symbol
: > $V/callers.tsv
for f in $S/census/cache/*.tsv; do a=$(basename $f | cut -c1-8); grep -F -x -f <(awk -F'\t' '{print $3}' $V/homes.tsv) <(cut -f1 $f | tail -n +2) 2>/dev/null | while read s; do echo -e "$a\t$s" >> $V/callers.tsv; done; done
sort -u $V/callers.tsv -o $V/callers.tsv
( cut -f1 $V/homes.tsv; cut -f1 $V/callers.tsv ) | sort -u > $V/only.txt
echo "homes $(wc -l < $V/homes.tsv) callers $(wc -l < $V/callers.tsv) objects $(wc -l < $V/only.txt)"
source $S/wine/env.sh >/dev/null 2>&1
export FABLE_ROOT=$W LP=$V ONLY=$V/only.txt FABLE_VC71_VS2003=$S/wine/vc71rtm_vs2003
rm -rf $V/obj; mkdir -p $V/obj; cd $W; nice -n 10 python3 tools/decomp_pipeline/linux_lane/lane_tools/link_first/probe/build_objs.py 2 > $V/build.log 2>&1 || true
ls $V/obj | wc -l
