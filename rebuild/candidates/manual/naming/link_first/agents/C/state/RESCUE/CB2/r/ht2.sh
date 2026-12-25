S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2
while ! grep -q HD11_DONE $L/r/hd11.log; do sleep 10; done
sed "s#W=\$S/wt_cb2_g#W=\$S/wt_cb2_h#g" $L/r/headtab.sh > $L/r/headtab_h.sh
flock $S/lanes/trial.lock nice -n 19 bash $L/r/headtab_h.sh $L/r/rest_tabs.out $(cat $L/r/rest_rows.txt) > $L/r/ht2.log 2>&1
