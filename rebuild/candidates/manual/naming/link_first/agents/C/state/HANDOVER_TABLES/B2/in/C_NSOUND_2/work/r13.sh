# r13.sh: after r12.sh: the tables again (01211d52 joins, its test and four landed tests of C_NHEAD_3 respelled), what depends on them, the error controls. End word R13DONE in r13.log
S=SCRATCH; L=$S/lanes/CD2; cd $L/n2; K="flock $S/lanes/trial4.lock nice -n 19"; : > r13.log; say(){ echo "== $* $(date +%H:%M)" >> r13.log; }
D="source $L/ht.sh >/dev/null 2>&1; S=$S; L=$L; export S L FABLE_EXE; cd $L/n2"
say fill; bash fill.sh > fill.log 2>&1; bash $L/tools/unwpar.sh C_NSOUND_2 >> fill.log 2>&1; grep '^[0-9]* rows\|joining\|NO LINE\|issing\|Error\|handler lines\|MISSING' fill.log | cut -c1-250 >> r13.log; I=$L/in/C_NSOUND_2
say retail; for x in "rows.txt src obj/n retail" "joined.txt js jo retail_joined"; do set -- $x; [ $3 = jo ] && for r in $(cat joined.txt); do cp joinobj/$r.new.obj jo/$r.obj; done; $K python3 $S/swarm/copiesonly.py $1 $2 $2 $3 $3 - - --tables $L/tree --hand $I/HAND.tsv --retail > out/$4.tsv 2> out/$4.err; cut -f2 out/$4.tsv | sort | uniq -c >> r13.log; grep -v EQUAL out/$4.tsv | cut -c1-300 >> r13.log; done
grep ' PASS' run1.log | awk '{print $1" PASS"}' > tests.tsv
$K python3 $S/swarm/copiesonly.py 00c259c0 head src obj/h obj/n $I/CATALOG_EDITS.tsv tests.tsv --tables $L/tree --hand $I/HAND.tsv >> r13.log 2>&1
say unwind; $K bash -c "$D; python3 unwt.py" > unwt.log 2>&1 </dev/null; cat unwt.log >> r13.log; $K bash -c "$D; python3 ehtry2.py" > ehtry.log 2>&1 </dev/null; grep -c 'PASS$' ehtry.log >> r13.log; tail -1 ehtry.log >> r13.log; grep -v 'PASS$' ehtry.log | cut -c1-300 >> r13.log
say controls; $K bash -c "$D; NPL=6 python3 objmut.py" > k1.log 2>&1 </dev/null; echo K1DONE >> k1.log; cat k1.log >> r13.log; $K bash -c "$D; NPL=60 python3 objmut.py 00c259c0 00c47f10" > k8.log 2>&1 </dev/null; cat k8.log >> r13.log
say end; echo R13DONE >> r13.log
