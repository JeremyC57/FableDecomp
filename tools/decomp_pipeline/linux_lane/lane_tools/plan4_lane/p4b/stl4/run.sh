#!/bin/bash
# run.sh ADDR [NEWSELF|AUTO] [DEFSET] [nodraft]: draft (unless 4th arg), probe with AUTOMAP, pkscreen
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; export S; cd $S/p4b/stl4
a=$1; N=${2:-AUTO}; [ -z "$4" ] && python3 mk.py $a ${3:-A} >/dev/null
AUTOMAP=1 T=${T:-12} bash p.sh $a "$N"
[ -f obj/$a.port.obj ] && bash pkscreen.sh $a "$(cat obj/$a.new)"
S=$S python3 chk.py $a
python3 -c "import sys;S=sys.argv[1];a=sys.argv[2];r={l.split(chr(9))[0]:l.split(chr(9))[2] for l in open(S+\"/p4b/r7/R7_VARIANTS.tsv\")};print(\"SELF\",a,(\"self==R7 canonical\" if open(S+\"/p4b/stl4/obj/\"+a+\".new\").read()==r.get(a) else \"self not an R7 row or differs\"))" $S $a
