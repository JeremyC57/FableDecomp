# runs the landed tests of tw.sh with the kit's headers (kit_tests.py of the gate, unchanged; a test folder of its own under kt)
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh; S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; R=$L/r/C_WEATHER_1; W=$S/wt_cb2_h
bash $R/tw.sh > $R/t33.txt; awk 'NR==FNR{k[$1]=1;next} !($1 in k)' $R/in.txt $R/t33.txt > $R/t33out.txt
D=$L/kt/codex_review/kits/WE3; mkdir -p $D/stage/rebuild/include; cp -r $R/inc/. $D/stage/rebuild/include/; awk '{print $1}' $R/t33out.txt > $D/rows.txt
cd $W; while read a f; do [ -f $f ] || { mkdir -p $(dirname $f); git show HEAD:$f > $f; }; done < $R/t33out.txt
FABLE_ROOT=$W W=$W S=$L/kt nice -n 8 python3 $LT/link_first/coordinator/kit_tests.py WE3 > $R/t33.out 2>&1; echo "rc $? T33_DONE" >> $R/t33.out
