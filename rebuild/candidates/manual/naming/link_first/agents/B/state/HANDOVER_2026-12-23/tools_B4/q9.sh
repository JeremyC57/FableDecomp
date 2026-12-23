cd LANEROOT/p9_b4
while kill -0 $1 2>/dev/null; do sleep 3; done
while true; do for k in k_l2 k_o9s k_lib k_last k_o10 k_pf k_chk k_ha k_sb k_lo; do [ -f $k/GO ] && { rm $k/GO; bash $k/chain.sh; }; done; sleep 5; done
