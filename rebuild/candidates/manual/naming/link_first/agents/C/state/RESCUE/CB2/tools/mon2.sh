S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2
f(){ (grep -E "GATES_PASS|PASSED|STOP|FAIL" $L/gates.out | tail -1; git -C $S/wt_cb2_g log --format=%s -15 origin/FullDecomp-C | grep -E "^land"; grep -HE "^(PRE6 (OK|STOP)|BK STOP|GO STOP|GO done|RK1 STOP|A6_DONE)" $L/bk_C_*.out $L/r/C_*/go.out $L/r/C_*/access.txt | sed "s#$L/##") 2>/dev/null | sort -u; }
p=$(mktemp -p $L); q=$(mktemp -p $L); f > $p; while sleep 15; do f > $q; diff $p $q | grep '^>'; cp $q $p; done
