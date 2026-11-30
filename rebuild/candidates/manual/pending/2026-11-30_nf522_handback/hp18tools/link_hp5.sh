#!/usr/bin/env bash
# link_hp5.sh: definers' HEAD objects (0x009F2DC0, 0x009F36E0; census compiles, catalog flags: none), then the /FORCE link gate
# (link_dups.py) HEAD set v NEW set for every HP5 row (46) + the definers, per unit and whole, and a planted control.
W=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF522
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; O=$W/evidence/link; mkdir -p $O $W/work/def
FABLE_ROOT=$W/work/root_head timeout 900 python3 -I -B $W/tools/ccl.py rebuild/src/compiled/00/9f/CVertexBufferWin32_DoUnlock_009f2dc0.cpp $W/work/def/009f2dc0.obj > $W/work/def/009f2dc0.log 2>&1
FABLE_ROOT=$W/work/root_head timeout 900 python3 -I -B $W/tools/ccl.py rebuild/src/compiled/00/9f/CSurface_CopyFromUnsignedDataToSignedSurface_009f36e0.cpp $W/work/def/009f36e0.obj > $W/work/def/009f36e0.log 2>&1
DEF="$W/work/def/009f2dc0.obj $W/work/def/009f36e0.obj"
hd() { case $1 in 004a*) ls $W/work/g/c_head0/$1/wd/*/*/$1/$1.obj;; *) ls $W/work/g/head0/$1/wd/*/*/$1/$1.obj;; esac; }
nw() { case $1 in 00a673e0|00a67da0|009f33e0|009f40a0|009f3b00) ls $W/work/g/new_s2/$1/wd/*/*/$1/$1.obj;; 004a*) ls $W/work/g/c_new_s/$1/wd/*/*/$1/$1.obj;; *) ls $W/work/g/new_s/$1/wd/*/*/$1/$1.obj;; esac; }
L() { timeout 900 python3 -I -B $W/tools/link_dups.py $O "$@"; }
set_h() { for a in "$@"; do hd $a; done | tr '\n' ' '; }
set_n() { for a in "$@"; do nw $a; done | tr '\n' ' '; }
CV="009fccf0 009fcd10 00a673e0 00a67420 00a67460 00a674b0 00a67730 00a67770 00a67da0 00a67410 00a677d0 00a67860 00a67950 00a67a20 00a67480"
CS="009f33e0 009f40a0 009f3b00"; CT=$(cat $W/work/cst_addrs.txt)
L cvolume $(set_h $CV) -- $(set_n $CV) > $O/cvolume.txt 2>&1
L csurface $(set_h $CS) $DEF -- $(set_n $CS) $DEF > $O/csurface.txt 2>&1
L cscriptthing $(set_h $CT) -- $(set_n $CT) > $O/cscriptthing.txt 2>&1
L whole $(set_h $CV $CS $CT) $DEF -- $(set_n $CV $CS $CT) $DEF > $O/whole.txt 2>&1
mkdir -p $W/work/plant; cp $(hd 004aadc0) $W/work/plant/004aadc0_head_copy.obj; cp $(hd 004aade0) $W/work/plant/004aade0_head_copy.obj
L control $(set_n $CV $CS $CT) $DEF -- $(set_n $CV $CS $CT) $DEF $W/work/plant/004aadc0_head_copy.obj $W/work/plant/004aade0_head_copy.obj > $O/control.txt 2>&1
echo LINKDONE > $W/work/link.done
