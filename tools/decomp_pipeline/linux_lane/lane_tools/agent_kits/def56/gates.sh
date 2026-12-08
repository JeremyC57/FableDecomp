#!/bin/bash
# gates.sh <run> [headrun]: relsym on the new objects; pk_all on each new object and its HEAD object (headrun's lvw_head_ns); NEQ diff
while [ -e /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/LANDING_IN_PROGRESS ]; do sleep 60; done
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF56; W=$S/w23/wt_DEF56; R=$A/runs/$1; K=$A/runwork/$1_work; H=$A/runwork/${2:-$1}_work/lvw_head_ns; E=$R/evidence; mkdir -p $E
PK=$W/tools/decomp_pipeline/linux_lane/lane_tools/pk_all/pk_all.py; cd $W
{ echo address; cat $R/rows.txt; } > $K/rows_hdr.tsv
RUNSELF=$R/SELF_SYMBOLS.tsv python3 $A/gen/relsym.py $K/lvw_new_ns $K/rows_hdr.tsv > $E/RELSYM.txt 2>&1; tail -1 $E/RELSYM.txt
for a in $(cat $R/rows.txt); do
  n=$(find $K/lvw_new_ns -name "$a.obj" | head -1); h=$(find $H -name "$a.obj" | head -1)
  leaf=$(sed -n "s/^\/\/ Leaf: \(\S*\).*/\1/p" $R/rows/$a.cpp | head -1)
  FABLE_ROOT=$W python3 -I -B $PK $n $a --leaf="$leaf" --tsv > $E/pk_new_$a.tsv 2>&1
  [ -n "$h" ] && FABLE_ROOT=$W python3 -I -B $PK $h $a --leaf="$leaf" --tsv > $K/pk_head_$a.tsv 2>&1
  echo "$a new: $(cut -f1 $E/pk_new_$a.tsv | grep -v "^#" | sort | uniq -c | tr '\n' ' ') head: $(cut -f1 $K/pk_head_$a.tsv 2>/dev/null | grep -v "^#" | sort | uniq -c | tr '\n' ' ')"
  grep -P "^NEQ" $E/pk_new_$a.tsv | cut -f10 | sort > $K/neqn; grep -P "^NEQ" $K/pk_head_$a.tsv 2>/dev/null | cut -f10 | sort > $K/neqh
  comm -23 $K/neqn $K/neqh | sed "s/^/  NEW NEQ $a /"
  grep -v "^#" $E/pk_new_$a.tsv | cut -f10 | sort > $K/syn; grep -v "^#" $K/pk_head_$a.tsv 2>/dev/null | cut -f10 | sort > $K/syh
  comm -23 $K/syn $K/syh | sed "s/^/  GAINED $a /" | head -20
done
