#!/usr/bin/env bash
# job_link.sh <b> <plant addr>: definer link for batch <b> (RHP8-6): X = emitter HEAD objects + HEAD objects of every landed row whose self /
# self_leaf is a symbol a batch object gains (gained.txt `:self` hits, compiled into work/<b>/obj_x); unit X+HEAD v X+new; control X+new v
# X+new+byte copy of <plant addr>'s new object. EXPECT_link.txt must exist first.
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; A=$S/w22/agentNF530; W=$A/work; R=rebuild/src/compiled
b=$1; f=$2; B=$A/batches/$b; E=$B/evidence; V=$W/$b; [ -f $E/link/EXPECT_link.txt ] || { echo NO_EXPECT; exit 1; }
ROWS="$(cat $B/rows.txt | tr '\n' ' ')"
XA=""; for x in $(grep -oP '\b[0-9a-f]{8}(?=:self)' $E/gained.txt | sort -u); do echo " $ROWS " | grep -q " $x " && continue; [ -f $V/obj_w/$x.obj ] && continue; XA="$XA $x=$(ls $R/*/*/*_$x.cpp | head -1)"; done
[ -n "$XA" ] && bash $A/hptools/job_obj.sh $V/obj_x - $XA
mkdir -p $V/plant; cp $V/obj_n/$f.obj $V/plant/plant_$f.obj
X=""; for o in $(ls $V/obj_w/*.obj $V/obj_x/*.obj 2>/dev/null); do bn=$(basename $o); [ $o != $V/obj_x/$bn ] || [ ! -f $V/obj_w/$bn ] && X="$X $o"; done; H=""; N=""; for a in $ROWS; do H="$H $V/obj_h/$a.obj"; N="$N $V/obj_n/$a.obj"; done
timeout 900 python3 -I -B $A/hptools/link_dups.py $E/link unit $X $H -- $X $N > $E/link/unit.txt 2>&1
timeout 900 python3 -I -B $A/hptools/link_dups.py $E/link control $X $N -- $X $N $V/plant/plant_$f.obj > $E/link/control.txt 2>&1
echo "X: $X" > $E/link/X.txt; echo JOBDONE > $W/link_$b.done
