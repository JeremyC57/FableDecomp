# checks and gates: the first kit (in landing order) that is built and has no HOLD; each kit once per build (file GATED)
cd LANEROOT/p9_b4; L="k_lo:B_LEFTOVER_1 k_ha:B_HEROABILITY_1 k_sb:B_SOUNDBANK_1 k_l2:B_LEFTOVER_2 k_o9s:B_TARGETSORT_1 k_lib:B_LIBPK_1 k_last:B_LAST_1 k_o10:B_SHAPES_1 k_pf:B_PROFILES_1 k_chk:B_CHUNKEDFILE_1"
while kill -0 $1 2>/dev/null; do sleep 3; done
while true; do for p in $L; do k=${p%%:*}; n=${p##*:}
 if [ ! -f $k/HOLD ] && [ ! -f $k/GATED ] && grep -q CHAIN_END $k/bt.out 2>/dev/null && ! grep -q RESIDUAL_STOP $k/bt.out && grep -q BUILD_OK $k/runb.log; then touch $k/GATED; bash tools/wq.sh $k $n inc > $k/wq.out 2>&1; break; fi; done; sleep 5; done
