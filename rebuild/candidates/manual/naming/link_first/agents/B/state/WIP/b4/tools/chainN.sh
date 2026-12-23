# chainN.sh KDIR:KIT ... : post + gate, one kit after the other
for x in "$@"; do bash /opt/fable_lane/p9_b4/tools/seqN.sh ${x%%:*} ${x##*:}; done; echo CHAIN_DONE
