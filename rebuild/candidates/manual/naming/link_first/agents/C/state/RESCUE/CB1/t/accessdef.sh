#!/bin/bash
# accessdef.sh KIT: main's research/access_def.py on the built objects of a kit (s56_KIT/lv); result in s56_KIT/ACCESSDEF.txt, last line "accessdef 0" when no name has another letter and no object is missing (main, 2026-12-27)
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; K=${1:?}; X=$L/s56_$K; D=$X/accobj; mkdir -p $D; find $D -type l -delete
for a in $(cut -c1-8 $KITS/$K/rows.txt); do o=$X/lv/${a:0:2}/${a:2:2}/$a/$a.obj; [ -f $o ] && ln -s $o $D/$a.obj; done
W=${2:-$S/wt_coord} python3 $S/research/access_def.py $KITS/$K/rows.txt $D > $X/ACCESSDEF.txt 2>&1; echo "accessdef $?" >> $X/ACCESSDEF.txt; cut -c1-300 $X/ACCESSDEF.txt
