#!/bin/bash
# step7b.sh KIT OUT: the gate's step 7b alone (owner ports: LNK2005 symbols gained against HEAD's owner objects). Its functions and the step's text are cut out of the gate's own land_check.sh, not copied.
# OUT: folder of step4.sh with lv/ (new objects), own_head/ (HEAD objects) and NEXTFIX_SYMBOLS.txt of step 6b. Runs in $W, whose sources outside the kit are the base's.
SL=$L; NR=$KITS/$1; cd $W || exit 1; LT=tools/decomp_pipeline/linux_lane/lane_tools; KT=$LT/coordinator/kit; G=$KT/land_check.sh; L=$2; GATE_JOBS=1; export LT
stop() { echo "STOP7b $*"; exit 1; }; step() { :; }; owners=$(tail -n +2 $NR/OWNERS.tsv | cut -f1 | tr '\n' ' ')
T=$(mktemp -d $SL/nv/s7b.XXXX); cp -r $L/own_head $T/oh
sed -n '/^ccpre()/p;/^onetu() {/,/^}/p;/^plan() {/,/^}/p;/^gained()/p' $G > $T/f.sh; sed -n '/^# 7b\. the owner ports against/,/^  rm -rf \$L\/lnk_on/p' $G > $T/s.sh; [ -s $T/f.sh ] && [ -s $T/s.sh ] || stop "step not found in land_check.sh"
source $T/f.sh; source $T/s.sh; echo "7b OK"; rm -rf $T
