#!/bin/bash
# mksub.sh <run> <addr...>: sub-run of runs/all11 (rows.txt, head/payload.json filtered, orig/, runwork head oracle)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; A=$S/w23/agentDEF50; SRC=${SRC:-all11}
r=$1; shift; R=$A/runs/$r; K=$A/runwork/${r}_work; mkdir -p $R/rows $R/orig $R/head $R/evidence $K/head
printf "%s\n" "$@" > $R/rows.txt
python3 - $A/runs/$SRC/head/payload.json $R/head/payload.json "$@" <<'P'
import json,sys
d=json.load(open(sys.argv[1])); want=set(sys.argv[3:])
d["result"]["authored"]=[e for e in d["result"]["authored"] if e["address"] in want]
json.dump(d,open(sys.argv[2],"w"),indent=1); print(len(d["result"]["authored"]))
P
mkdir -p $K/head; cp $R/head/payload.json $K/head/payload.json; cp $A/runwork/${SRC}_work/head/oracle.tsv $K/head/
for a in "$@"; do cp $A/runs/$SRC/orig/$a.cpp $R/orig/; [ -f $A/runs/$SRC/orig/${a}_test.cpp ] && cp $A/runs/$SRC/orig/${a}_test.cpp $R/orig/; done; ls $R/orig | wc -l
