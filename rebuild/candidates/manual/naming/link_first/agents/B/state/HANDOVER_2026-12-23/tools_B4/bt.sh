#!/bin/bash
# bt.sh KDIR KIT ROWS N : build; prints the summary
cd LANEROOT/p9_b4; exec 8>w2.lock; flock 8;  [ -f $1/RB ] && export B4_CATALOG_EDITS=$PWD/$1/CATALOG_EDITS.tsv; bash tools/throw.sh $(cat $1/ON 2>/dev/null) > /dev/null; bash tools/cfill.sh; bash tools/runb.sh $1 $2 $3 $4 > $1/runb.log 2>&1; grep BUILD_ $1/runb.log; grep build: $1/build.log | cut -c1-300; sed 1d $1/out/LEFT.tsv | cut -c1-300
HAVE_W2=1 bash tools/vt.sh $1 > $1/vt.log 2>&1; grep -v "^==" $1/vt.log | cut -c1-330
