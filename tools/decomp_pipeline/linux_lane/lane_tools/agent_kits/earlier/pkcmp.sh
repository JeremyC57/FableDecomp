#!/bin/bash
while [ -e /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/LANDING_IN_PROGRESS ]; do sleep 60; done
# pkcmp.sh <headlvw> <newlvw> <outdir> <addr:leaf>...: pk_all --leaf on HEAD and new objects; prints NEQ / leafref-NEQ counts and new-only NEQ lines
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
W=$S/w23/wt_DEF32; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; H=$1; N=$2; O=$3; shift 3; mkdir -p $O; cd $W
for x in "$@"; do a=${x%%:*}; lf=${x#*:}
  for s in head new; do [ $s = head ] && L=$H || L=$N; o=$(find $L -name "$a.obj" | head -1)
    if [ -n "$o" ]; then python3 $T/pk_all/pk_all.py $o $a --tsv --merge-anon --fold-eg --leaf="$lf" > $O/pk_${s}_$a.tsv 2>&1; else echo NOOBJ > $O/pk_${s}_$a.tsv; fi; done
  k(){ awk -F'\t' '$1=="NEQ"{print $3"\t"$6"\t"$7"\t"$8"\t"$10}' $1 | sort; }
  echo "$a head NEQ=$(grep -cw NEQ $O/pk_head_$a.tsv) lr=$(awk -F'\t' '$1=="NEQ"&&$8=="y"' $O/pk_head_$a.tsv|wc -l) new NEQ=$(grep -cw NEQ $O/pk_new_$a.tsv) lr=$(awk -F'\t' '$1=="NEQ"&&$8=="y"' $O/pk_new_$a.tsv|wc -l) newonly=$(comm -13 <(k $O/pk_head_$a.tsv) <(k $O/pk_new_$a.tsv) | wc -l) headonly=$(comm -23 <(k $O/pk_head_$a.tsv) <(k $O/pk_new_$a.tsv) | wc -l)"
  comm -13 <(k $O/pk_head_$a.tsv) <(k $O/pk_new_$a.tsv) | cut -c1-160 | sed 's/^/   NEW: /'
done
