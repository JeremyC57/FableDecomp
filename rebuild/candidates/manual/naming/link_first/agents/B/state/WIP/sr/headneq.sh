#!/bin/bash
# headneq.sh KIT addr... : differing copies (NEQ) of a row at HEAD (wt_coord) against the kit's reviewed object; prints only what the kit gains or loses
S=/opt/fable_lane; W=$S/wt_coord; K=$1; shift; T=$S/sr/merge/w/rv_B_HEADCHK
one(){ a=$1; f=$(cd $W; ls rebuild/src/compiled/*/*/*_$a.cpp); d=$T/$a; rm -rf $d; mkdir -p $d; fl=$(grep -m1 '^// *Flags:' $W/$f | tr -d '\r' | sed 's/.*Flags: *//;s/ (.*//')
 bash -c "source $S/sr/SR8/env.sh; export FABLE_ROOT=$W; cd \$FABLE_ROOT; timeout 300 python3 -I -B \$LT/pk_all/one.py $W/$f $a $d $fl" > $d/out 2>&1
 n(){ grep -E '^ +NEQ' $1 | awk '{print $3}' | sort -u; }; k=$S/sr/merge/w/rv_$K/$a/out
 echo "$a HEAD $(n $d/out | wc -l) kit $(n $k | wc -l) GAINED[$(comm -13 <(n $d/out) <(n $k) | tr '\n' ' ')] LOST[$(comm -23 <(n $d/out) <(n $k) | tr '\n' ' ')]"; }
for a in "$@"; do one $a & [ $(jobs -r | wc -l) -ge 2 ] && wait -n; done; wait
