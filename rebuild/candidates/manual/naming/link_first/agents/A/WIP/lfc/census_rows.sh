#!/bin/bash
# census_rows.sh KIT_DIR: measure HEAD's own source of the kit's rows (link_first/coordinator/census/drv.py) where the census cache has no entry for it, so that
# step 7d's headgrade reads HEAD's real grade (C_ALIGN_1, 2026-12-26: 0x004E0860 had none here). Only measures; writes nothing in a git tree.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; cd $S/wt_coord || exit 1
[ -z "$(git status --porcelain -- rebuild/src rebuild/include rebuild/oracles rebuild/build_candidates.ps1 tools)" ] || { echo "census_rows: wt_coord is not clean, nothing measured"; exit 1; }
L=$S/oc/census_rows.$$; tr -s ' \n' '\n' < $1/rows.txt | grep -E '^[0-9a-f]{8}$' > $L
source $S/wine/env.sh >/dev/null; export S FABLE_ROOT=$S/wt_coord WINEPREFIX=$S/wine/prefix2 FABLE_VC71_VS2003=$S/wine/vc71rtm_vs2003 CENSUS_OVERRIDE=$S/census/ovr.json CENSUS_TAG=q$$- PYTHONDONTWRITEBYTECODE=1
(setsid timeout 40 wine cmd /c exit >/dev/null 2>&1 </dev/null)
timeout ${LIM:-110} python3 $S/census/drv.py 0 1 $L > $L.out 2>&1; echo "census_rows rc $? : $(wc -l < $L) rows"
while read a; do f=$(git ls-files "rebuild/src/compiled/*_$a.cpp"); [ -n "$f" ] || continue; h=$(git show HEAD:$f | sha1sum | cut -c1-40); g=$(head -1 $S/census/cache/$a.$h.tsv 2>/dev/null | cut -f2); case "$g" in MATCH|RELOCATION_MATCH) ;; *) echo "  $a: ${g:-no entry}";; esac; done < $L; rm -f $L $L.out
