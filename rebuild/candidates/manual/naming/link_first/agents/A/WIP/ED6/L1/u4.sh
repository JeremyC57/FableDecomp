# u4.sh DIR : the seven functions of the two particle units in DIR/on/obj against Fable.exe, and the differing copies
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; K=$S/keep/ED6; O=$1/on/obj
while read s a o; do python3 $K/L1/cpeq.py "$s" $a $O/$o.obj | cut -c1-90; done <<'E'
?ClearParticle@CPart 00af5090 00af5090
?DeleteAllParticles@CPart 00af56e0 00af5090
?ClearAll@CPart 00af7b00 00af5090
?ClearDecal@CPart 00af5430 00af5430
?DeleteAllDecals@CPart 00af5770 00af5430
?ClearAll@CDecal 00af7c50 00af5430
??1CDecal 00af7c10 00af5430
E
python3 $K/L1/landed.py $1 | cut -c1-200
