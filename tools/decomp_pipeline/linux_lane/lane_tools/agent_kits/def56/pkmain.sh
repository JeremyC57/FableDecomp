#!/bin/bash
# pkmain.sh <run>: pk_all of each new object against the MAIN repo's current bindings (FABLE_ROOT=/home/user/FableDecomp, read-only,
# python -I -B) and the same against the worktree; prints per row the counts and every symbol whose status differs; evidence/PK_MAIN.txt
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF56; W=$S/w23/wt_DEF56; M=/home/user/FableDecomp; R=$A/runs/$1; K=$A/runwork/$1_work
for a in $(cat $R/rows.txt); do leaf=$(sed -n "s/^\/\/ Leaf: \(\S*\).*/\1/p" $R/rows/$a.cpp | head -1); o=$(find $K/lvw_new_ns -name "$a.obj"|head -1)
  (cd $M && FABLE_ROOT=$M python3 -I -B $M/tools/decomp_pipeline/linux_lane/lane_tools/pk_all/pk_all.py $o $a --leaf="$leaf" --tsv) | grep -v "^#" | awk -F'\t' '{print $10"\t"$1"\t"$3}' | sort > $K/pkM_$a.tsv
  grep -v "^#" $R/evidence/pk_new_$a.tsv | awk -F'\t' '{print $10"\t"$1"\t"$3}' | sort > $K/pkW_$a.tsv
  echo "$a main: $(cut -f2 $K/pkM_$a.tsv | sort | uniq -c | tr '\n' ' ') | worktree: $(cut -f2 $K/pkW_$a.tsv | sort | uniq -c | tr '\n' ' ')"
  diff $K/pkW_$a.tsv $K/pkM_$a.tsv | grep "^[<>]" | cut -c1-200 | sed 's/^/   /'
done | tee $R/evidence/PK_MAIN.txt
