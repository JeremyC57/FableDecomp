#!/bin/bash
# redo.sh KDIR KIT : README moves template back, the kit's edits in place on a clean tree of the same base, then full2.sh (kitfin, moves, rmoves, after)
source LANEROOT/p9_b7/env2; B=$S/p9_b7; K=$1; cd $W; python3 - $K <<'P'
import re,sys
p=sys.argv[1]+'/README.md'; s=open(p).read(); s=re.sub(r'\*\*EXPECTED_MOVES \(\w+\)\.\*\*[^\n]*\n(?:- [^\n]*\n)*(?:Nothing[^\n]*\n)?','**EXPECTED_MOVES (__NM__).** __MOVES__\n',s); assert '(__NM__).** __MOVES__' in s; open(p,'w').write(s)
P
git reset -q --hard; git clean -fdq -- rebuild ghidra_out docs tools naming; git apply $K/edits.patch || { echo FULL_STOP edits; exit 1; }
[ ! -s $K/newhdr.txt ] || for h in $(cat $K/newhdr.txt); do cp $K/$(basename $h) $W/$h; done
exec bash $B/tools2/full2.sh $1 $2
