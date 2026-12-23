# chainN.sh KDIR:KIT ... : post + gate, one kit after the other
for x in "$@"; do bash LANEROOT/p9_b4/tools/seqN.sh ${x%%:*} ${x##*:}; done; echo CHAIN_DONE
