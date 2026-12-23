# late.sh : waits for the end of run_IL6, then: all tests, all rows that set the macro of CString.h, their objects' names, all mutants. Log $L/late.log
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/NE4.env; E=$KEEP/BANK_CLASS_1; export WINEPREFIX=$S/wine/prefix2; cd $L/bcT
bash $E/tt.sh $(cat $L/rr.txt) > $L/tt_all.log 2>&1; echo "tests not 0: $(grep -E '^[0-9a-f]{8} ' $L/tt_all.log | grep -vcE '^[0-9a-f]{8} (\(linked with the row object\) )?0 ')"
awk '$2==""{print $1}' $L/p23.txt | grep ^0 > $L/p23r.txt; bash $E/all.sh $L/p23r.txt; tail -1 $L/bc_all.log; grep -v EQUAL $L/bc_all.log | cut -c1-200 | head; cp $L/bc_all.log $E/p23.log
grep -lF '??6CString@@QAIAAV0@PBG@Z' $L/bc/*.n.obj; echo "old name: $(grep -lF '??6CString@@QAIAAV0@PBG@Z' $L/bc/*.n.obj | wc -l)"
FABLE_ROOT=$L/bcT nice -n 10 python3 $E/mutants.py > $E/mutants.log 2>&1; tail -3 $E/mutants.log; echo "## END"
