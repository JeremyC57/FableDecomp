#!/bin/bash
# pkbind.sh <run>: pk_all of each row's HEAD and new object with the four CActionParam spellings + EBOOL simulated (x/addrs_bind.tsv);
# prints per row EQ->NEQ / NEQ->EQ / other changes, and writes evidence/PK_BINDING_SIM.txt
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF56; W=$S/w23/wt_DEF56; R=$A/runs/$1; K=$A/runwork/$1_work; PK=$W/tools/decomp_pipeline/linux_lane/lane_tools/pk_all/pk_all.py; cd $W
for a in $(cat $R/rows.txt); do leaf=$(sed -n "s/^\/\/ Leaf: \(\S*\).*/\1/p" $R/rows/$a.cpp | head -1)
  for s in head new; do o=$(find $K/lvw_${s}_ns -name "$a.obj"|head -1); FABLE_ROOT=$W python3 -I -B $PK $o $a --leaf="$leaf" --tsv --addrs=$A/x/addrs_bind.tsv | grep -v "^#" | awk -F'\t' '{print $10"\t"$1}' | sort > $K/pkB_${s}_$a.tsv; done
  python3 - $K/pkB_head_$a.tsv $K/pkB_new_$a.tsv $a <<'P'
import sys
h=dict(l.rstrip("\n").split("\t") for l in open(sys.argv[1]) if "\t" in l); n=dict(l.rstrip("\n").split("\t") for l in open(sys.argv[2]) if "\t" in l)
up=[k for k in n if h.get(k)=="NEQ" and n[k]=="EQ"]; dn=[k for k in n if h.get(k)=="EQ" and n[k]=="NEQ"]
oth=[f"{k[:70]} {h.get(k,'-')}->{n.get(k,'-')}" for k in set(h)|set(n) if h.get(k)!=n.get(k) and k not in up and k not in dn]
print(f"{sys.argv[3]} NEQ->EQ {len(up)} EQ->NEQ {len(dn)} other {len(oth)} | up: {' '.join(x[:40] for x in up)}"+("".join("\n   DOWN "+x for x in dn))+("".join("\n   "+x for x in oth)))
P
done | tee $R/evidence/PK_BINDING_SIM.txt
