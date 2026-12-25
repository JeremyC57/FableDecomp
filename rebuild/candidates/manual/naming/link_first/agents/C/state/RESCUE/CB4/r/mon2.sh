# mon.sh: one line for each new event of the queue, the gate, the trials (only lines written after the start; state in r/mon.seen so a restart does not repeat)
L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4; F=$L/r/mon.seen; touch $F
say(){ grep -qxF -- "$1" $F || { [ -n "$Q" ] || echo "$1"; echo "$1" >> $F; }; }
scan(){ for K in C_DEFTAB_1 C_DEFTAB_6 C_DEFTAB_2F C_DEFTAB_4F C_DEFTAB_3F C_DEFTAB_5 C_DEFTAB_3G C_DEFTAB_10 C_CPERSIST_1 C_PRIMTAB_1 C_PRIMTAB_2 C_PRIMTAB_3 C_SHADERTAB_1 C_SIG_3; do
 for x in "$K.chain.log:STOP" "r/$K.pt.out:STOP" "$K.pb.log:PREBDONE" "r/$K.after.out:NO PRECHECK" "r/$K.after.out:== sha" "r/$K.tests.out:KIT_TESTS"; do f=$L/${x%%:*}; [ -f $f ] || continue; l=$(grep -a -m1 -- "${x#*:}" $f | cut -c1-150); [ -n "$l" ] && if [ "${x#*:}" = STOP ]; then say "$K ${x%%:*} $(echo $l | cut -c1-60)"; else say "$K ${x%%:*} $(stat -c %Y $f | xargs -I{} date -d @{} +%d-%H:%M) $l"; fi; done; done
 for f in $L/r/gate_mc1.out $L/r/gate_*.out; do [ -f $f ] && [ -n "$(find $f -mmin -600)" ] && grep -aE "NOT GATED|STOP|PASS|FAIL|ALLDONE" $f | cut -c1-170 | while read -r l; do say "$(basename $f) $l"; done; done
 [ -f $L/r/stop6.txt ] && while read -r l; do say "stop: $l"; done < $L/r/stop6.txt
 grep -a QUEUE7DONE $L/r/queue7.out > /dev/null && say "QUEUE7DONE $(stat -c %Y $L/r/queue7.out)"; grep -qa RUN1SDONE $L/tt/w1s.log 2>/dev/null && say "RUN1SDONE $(stat -c %Y $L/tt/w1s.log)"; grep -qa SWEEP2DONE $L/tt/as.log 2>/dev/null && say "SWEEP2DONE"
 for x in p3k:P3DONE cl2:CL2DONE; do grep -qa "${x#*:}" $L/r/${x%%:*}.out 2>/dev/null && say "${x#*:} $(stat -c %Y $L/r/${x%%:*}.out)"; done
 for f in d3q d3r d3s d10b pt2 pt3 pt4 pt1 sh1 oth p4; do [ -f $L/r/$f.out ] && tail -1 $L/r/$f.out | grep -q '^DONE' && say "$f trial DONE $(stat -c %Y $L/r/$f.out)"; done; }
[ -n "$1" ] && { Q=1; scan; Q=; }
while :; do scan; sleep 20; done
