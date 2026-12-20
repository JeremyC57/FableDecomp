#!/bin/bash
# r3v/run.sh: rule 3 verification at the wt_census HEAD (run after a census refresh that includes every pilot landing).
# homes -> symbols (LANDED_STATE), definers (orphan_cache D lines, any entry) + homes -> compile (build_objs ONLY) -> check.py (comdat_cmp) -> link w/o /FORCE:MULTIPLE.
set -e
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; V=$S/r3v; W=$S/wt_census
# home address -> object that holds it (thin 00658301 lives in parent 0065ef94's TU)
HOMES="004ab000 00814be0 00660848 00658301 004349e0 0056a860 0056a880 00639b70 0048da30 007331e0 004c7930 00548690 006cf900 006f90b0 006f90c0 007e0670 004aa8b0"
L=$S/census/out/census/LANDED_STATE.tsv; : > $V/homes.tsv
for a in $HOMES; do o=$a; [ $a = 00658301 ] && o=0065ef94; awk -F'\t' -v a=$a -v o=$o '$1==a{print a"\t"o"\t"$2"\t"$6}' $L >> $V/homes.tsv; done
cut -f4 $V/homes.tsv > $V/syms.txt
( cd $S/orphan_cache; while read s; do grep -rlP "^D\t\Q$s\E$" . | cut -c3-10; done < $V/syms.txt ) | sort -u > $V/definers.txt
( cut -f2 $V/homes.tsv; cat $V/definers.txt; cat $V/text_cands.txt 2>/dev/null ) | sort -u > $V/only.txt
echo "homes $(wc -l < $V/homes.tsv) definers $(wc -l < $V/definers.txt) objects $(wc -l < $V/only.txt)"
source $S/wine/env.sh >/dev/null 2>&1
export FABLE_ROOT=$W LP=$V ONLY=$V/only.txt FABLE_VC71_VS2003=$S/wine/vc71rtm_vs2003
rm -rf $V/obj; mkdir -p $V/obj; cd $W; nice -n 10 python3 tools/decomp_pipeline/linux_lane/lane_tools/link_first/probe/link_chunk/build_objs.py 2 > $V/build.log 2>&1 || true
echo "objects built $(ls $V/obj | wc -l)"
python3 $V/check.py | tee $V/check.out
# link all objects, no /FORCE:MULTIPLE
LINK=$(dirname $(python3 -c "import sys; sys.path.insert(0,'$W/tools/decomp_pipeline'); import verify_and_land as V; print(V.CL_EXE)"))/link.exe
cd $V/obj; wine "$LINK" /nologo /DLL /NOENTRY /NODEFAULTLIB /FORCE:UNRESOLVED /SAFESEH:NO /OUT:r3v.dll *.obj > $V/link.out 2>&1 || true
echo "link: LNK2005 lines total $(grep -c LNK2005 $V/link.out), on home symbols $(grep LNK2005 $V/link.out | grep -c -F -f $V/syms.txt)"
