#!/usr/bin/env bash
# link_hp5_census.sh: the whole-set /FORCE link again with the 6 colliding CScriptThing addresses held (HEAD objects in both sets) and
# every census object (44 landed NScript rows with pick-any copies of the 6 names; work/census) in both sets. Control: the new 0x004AAAF0
# object (strong ?MsgIsKilledBy@CScriptThing) planted into the new set must add duplicates against the census copies.
W=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF519
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; O=$W/work/linkbin/census; mkdir -p $O $W/evidence/link_census
DEF="$W/work/def/009f2dc0.obj $W/work/def/009f36e0.obj"; CEN=$(head -n -1 $W/evidence/census_new_names.txt | awk '{print $1}' | sort -u | sed "s#^#$W/work/census/#; s#\$#.obj#" | tr '\n' ' ')
hd() { case $1 in 004a*) ls $W/work/g/c_head0/$1/wd/*/*/$1/$1.obj;; *) ls $W/work/g/head0/$1/wd/*/*/$1/$1.obj;; esac; }
nw() { case $1 in 009f33e0|009f40a0|009f3b00) ls $W/work/g/new_s2/$1/wd/*/*/$1/$1.obj;; 004a*) ls $W/work/g/c_new_s/$1/wd/*/*/$1/$1.obj;; *) ls $W/work/g/f_new_s/$1/wd/*/*/$1/$1.obj;; esac; }
L() { timeout 900 python3 -I -B $W/tools/link_dups.py $O "$@"; }
CV="009fccf0 009fcd10 00a673e0 00a67420 00a67460 00a674b0 00a67730 00a67770 00a67da0 00a67410 00a677d0 00a67860 00a67950 00a67a20 00a67480"
CS="009f33e0 009f40a0 009f3b00"; C22=$(cat $W/work/cst22.txt); H6="004aaaf0 004aab10 004aab30 004aabb0 004aabd0 004aabf0"
SH=$(for a in $CV $CS $C22 $H6; do hd $a; done | tr '\n' ' '); SN=$(for a in $CV $CS $C22; do nw $a; done; for a in $H6; do hd $a; done | tr '\n' ' ')
SN=$(echo $SN | tr '\n' ' ')
L whole $SH $DEF $CEN -- $SN $DEF $CEN > $W/evidence/link_census/whole.txt 2>&1
L control $SN $DEF $CEN -- $SN $DEF $CEN $(nw 004aaaf0) > $W/evidence/link_census/control.txt 2>&1
echo LINKDONE > $W/work/link_census.done
