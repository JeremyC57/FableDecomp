# tq.sh : runs the lines of tq.txt one after the other: "KIT OUT ROW.." = tr.sh; "! command" = under trial.lock
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; cd $L/r
while :; do l=$(flock $L/r/tq.lock bash -c "head -1 $L/r/tq.txt; sed -i 1d $L/r/tq.txt"); [ -n "$l" ] || { sleep 5; continue; }
 echo "$(date +%T) start $l" | cut -c1-150 >> tq.log
 if [ "${l:0:1}" = "!" ]; then flock $S/lanes/trial.lock nice -n 19 bash -c "${l:1}" > /dev/null 2>&1; else bash $L/r/tr.sh $l; fi
 echo "$(date +%T) end $l" | cut -c1-150 >> tq.log; done
