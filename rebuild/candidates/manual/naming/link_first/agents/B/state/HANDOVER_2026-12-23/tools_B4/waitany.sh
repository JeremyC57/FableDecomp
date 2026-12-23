# waitany.sh SECONDS : waits until a gate log, a build or a check changes its end state
cd LANEROOT/p9_b4; st(){ grep -l "GATES_PASS\|CHAIN_STOP" gate/B_*.log 2>/dev/null; grep -l "CHAIN_END" k_*/bt.out 2>/dev/null; grep -l "SEQN_DONE\|POST_STOP" k_*/post.log 2>/dev/null; cat k_lo/preonly.out; }
A=$(st | md5sum); for i in $(seq $(($1/10))); do sleep 10; [ "$(st | md5sum)" != "$A" ] && break; done; st | grep -v "k_[a-z]*[0-9]*/bt" | tail -3; date
for k in k_lo k_o9s k_last k_o10 k_lib k_pf k_chk k_l2; do echo "$k $(tail -1 $k/post.log 2>/dev/null | cut -c1-70) | $(tail -1 $k/bt.out | cut -c1-60) $(grep -h BUILD_ $k/bt.out | head -1 | cut -c1-40)"; done
