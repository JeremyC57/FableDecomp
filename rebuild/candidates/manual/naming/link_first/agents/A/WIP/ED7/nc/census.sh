#!/bin/bash
# census.sh LIST : lfc/census_rows.sh, but the tree is wt_gen (must stand on HEAD's text). Only measures.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; cd $S/wt_gen || exit 1
[ -z "$(git status --porcelain -- rebuild/src rebuild/include rebuild/oracles rebuild/build_candidates.ps1 tools)" ] || { echo "tree not clean, nothing measured"; exit 1; }
source $S/wine/env.sh >/dev/null; export S FABLE_ROOT=$S/wt_gen WINEPREFIX=$S/wine/prefix2 FABLE_VC71_VS2003=$S/wine/vc71rtm_vs2003 CENSUS_OVERRIDE=$S/census/ovr.json CENSUS_TAG=q$$- PYTHONDONTWRITEBYTECODE=1
(setsid timeout 40 wine cmd /c exit >/dev/null 2>&1 </dev/null)
timeout 500 nice -n 10 python3 $S/census/drv.py 0 1 $1; echo "rc $?"
while read a; do f=$(git ls-files "rebuild/src/compiled/*_$a.cpp"); h=$(git show HEAD:$f | sha1sum | cut -c1-40); g=$(head -1 $S/census/cache/$a.$h.tsv 2>/dev/null | cut -f2); echo "$a ${g:-no entry}"; done < $1 | sort -k2 | awk '{c[$2]++; if($2!~/^(RELOCATION_)?MATCH$/) print} END{for(i in c)print i,c[i]}'
