# round.sh : the trial tree from scratch: edit.py, changed.tsv, funclets.tsv, tests; compiles every changed row whose text or headers may differ (all of changed.tsv), old and new; pairs.txt; bindings. Log $L/round.log
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/NE4.env; E=$KEEP/BANK_CLASS_1; export WINEPREFIX=$S/wine/prefix2; cd $L/bcT
bash $E/again.sh 2>&1 | tail -2; python3 $E/changed.py; python3 $E/funclets.py; BANKBASE=$L/a2T python3 $E/tests.py
grep "^0" $E/rows_all.txt > $L/rr.txt; while read a; do [ -f $L/bc/$a.o.obj ] || echo $a; done < $L/rr.txt > $L/rr_old.txt; bash $E/ob.sh $L/rr_old.txt; cat $L/ob.log
bash $E/all.sh $L/rr.txt; grep -v EQUAL $L/bc_all.log | cut -c1-250; tail -1 $L/bc_all.log
for a in $(cat $L/rr.txt); do python3 $E/pairs.py $a 2>&1 | tail -40 | grep -v "	\$T"; done > $E/pairs.txt; grep -v "	" $E/pairs.txt | head -5
python3 $KEEP/bindchk.py $L/bc .n.obj $E/changed.tsv $(grep "^00" $E/rows_all.txt) 2>/dev/null | grep -v "self: $" | cut -c1-240 > $E/bind_left.txt; wc -l $E/bind_left.txt
bash $E/tt.sh $(cat $L/rr.txt) > $L/tt_all.log 2>&1; grep -vcE "^[0-9a-f]{8} 0 " $L/tt_all.log; echo "## END"
