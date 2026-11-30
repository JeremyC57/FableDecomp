#!/usr/bin/env bash
# pk_rec.sh <objdir> <addrs.txt> <outdir> [rec.json] [addrsfile]: pk_all --leaf=<the tracker rec self_leaf (R507-4)> --tsv on each object,
# with --addrs (default work/addrs_dr.tsv). Writes <outdir>/pk_<a>.tsv and <outdir>/leafcheck.txt (self v the # leaf line). Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP21
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; mkdir -p $3
REC=${4:-$A/work/trk/base0/status/rec.json}; AD=${5:-$A/work/addrs_dr.tsv}
for a in $(cat $2); do
  l=$(python3 -I -c "import json,sys; print(json.load(open(sys.argv[1])).get(sys.argv[2],{}).get('self_leaf',''))" $REC $a)
  [ -f $1/$a.obj ] || { echo "$a NOOBJ" >> $3/leafcheck.txt; continue; }
  timeout 900 python3 -I -B $A/tools/pk_all.py $1/$a.obj $a --leaf="$l" --addrs=$AD --tsv > $3/pk_$a.tsv 2>&1
  g=$(grep -m1 '^# leaf' $3/pk_$a.tsv | awk '{print $3}')
  [ "$g" = "$l" ] && echo "$a LEAF_OK $l" >> $3/leafcheck.txt || echo "$a LEAF_MISMATCH self=$l pk=$g" >> $3/leafcheck.txt
done
echo PKDONE >> $3/leafcheck.txt
