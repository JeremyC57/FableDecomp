#!/usr/bin/env bash
# link_hp3.sh: /FORCE link gates (link_dups.py) HEAD set v NEW set for the HP3 units (20 changed rows) plus the unchanged accessor
# definers (HEAD objects), per unit and whole, and a planted control (a second copy of the strong 0x009897C0 object).
W=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF520
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; O=$W/evidence/link; mkdir -p $O
o() { ls $W/work/$1/$2/wd/*/*/$2/$2.obj 2>/dev/null | head -1; }
hd() { case $1 in 0047cfc2|0047cfd3|0054a510|00437470|00437490|0054a4f0|00621720|00621c80) echo g1/head0;; 009d5410|009d5bf0) echo g2/head0;; 009897c0) echo g3/head0;; *) echo g4/head0;; esac; }
nw() { n=$(o gF/new_strict $1); [ -z "$n" ] && n=$(o gF/new0 $1); echo $n; }
L() { timeout 900 python3 -I -B $W/tools/link_dups.py $O "$@"; }
DEF=""; for a in 00407370  00439070  0047d78b  004a2f10  0054a530  0054a590  0054a6f0  0054bbb0  0056f30b  00587847  00589d30  0059e2c7  0059f304  005e78f0  005fce60  006286f0  0085c470; do DEF="$DEF $(o g1/head0 $a)"; done
P1="0047cfc2  0047cfd3  0054a510  00437470  00437490  0054a4f0  00621720  00621c80"
H=""; N=""; for a in $P1; do H="$H $(o $(hd $a) $a)"; N="$N $(nw $a)"; done
L profile $H $DEF -- $N $DEF > $O/profile.txt 2>&1
L freebuffer $(o g2/head0 009d5410) $(o g2/head0 009d5bf0) -- $(nw 009d5410) $(nw 009d5bf0) > $O/freebuffer.txt 2>&1
P3="009897c0  0079dcb0  004fca50  004fdbc0  004fe030  00507c30  00bf6530  00bf65b0  00bf8030  00bf8810"
H3=""; N3=""; for a in $P3; do H3="$H3 $(o $(hd $a) $a)"; N3="$N3 $(nw $a)"; done
L item3 $H3 -- $N3 > $O/item3.txt 2>&1
HA=""; NA=""; for a in $(cat $W/work/all_rows.txt); do HA="$HA $(o $(hd $a) $a)"; NA="$NA $(nw $a)"; done
mkdir -p $W/work/plant; cp $(nw 009897c0) $W/work/plant/009897c0_copy.obj
L whole $HA $DEF -- $NA $DEF > $O/whole.txt 2>&1
L control $NA $DEF -- $NA $DEF $W/work/plant/009897c0_copy.obj > $O/control.txt 2>&1
echo LINKDONE > $W/work/link.done
