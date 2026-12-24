#!/bin/bash
# chk.sh CMPDIR ROWFILE RENFILE : trial checks after fnsame: copies, clashes, doubles, tables, selection, tests (n.sh env)
D=$1; R=$(cat $2); cd $L/t
echo "== neq"; python3 $L/tools/neq_new.py $D $3 $R | cut -c1-260 | tail -40
echo "== clash6"; python3 $L/tools/clash6.py $D $2 $3 2>&1 | cut -c1-240 | tail -15
echo "== intra"; python3 $L/tools/intra.py $D $2 | cut -c1-240 | tail -15
echo "== vt"; bash $L/ba/vtsum.sh $D $R
echo "== sel"; python3 $L/tools/selchange.py $D $(for a in $R; do n=$(grep "^$a=" $3 | cut -d= -f2-); echo "$a${n:+=$n}"; done) | cut -c1-200
echo "== tests"; python3 $L/tools/tst.py $D $R | grep -v " PASS"
echo "== end"
