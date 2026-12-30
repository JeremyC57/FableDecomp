# r12.sh: every check of C_NSOUND_2 that needs no build tree, on the head of tree/BASE. After remake.sh. End word R12DONE in r12.log
S=SCRATCH; L=$S/lanes/CD2; cd $L/n2; K="flock $S/lanes/trial4.lock nice -n 19"; : > r12.log; say(){ echo "== $* $(date +%H:%M)" >> r12.log; }
D="source $L/ht.sh >/dev/null 2>&1; S=$S; L=$L; export S L FABLE_EXE; cd $L/n2"
say run1 on $(cat commit.txt); $K bash run1.sh > run1.log 2>&1 </dev/null; grep -c 'EQUAL' run1.log >> r12.log; grep -c ' PASS' run1.log >> r12.log; grep -v 'EQUAL\| PASS\|^==\|warning C4' run1.log | cut -c1-250 >> r12.log
say objects unlike the accepted ones; for r in $(cat rows.txt); do python3 cmpo.py obj/n/$r.obj $L/n2/b2300/obj/n/$r.obj || echo "n $r differs" >> r12.log; done
say tries; $K bash noobj.sh > noobj.log 2>&1 </dev/null; cat noobj.log >> r12.log
say joined; $K python3 join.py > join.log 2>&1 </dev/null; cat join.log >> r12.log
say fill; bash fill.sh > fill.log 2>&1; bash $L/tools/unwpar.sh C_NSOUND_2 >> fill.log 2>&1; grep '^[0-9]* rows\|joining\|NO LINE\|issing\|Error\|handler lines\|MISSING' fill.log | cut -c1-250 >> r12.log
say retail; I=$L/in/C_NSOUND_2; $K python3 $S/swarm/copiesonly.py rows.txt head src obj/n obj/n - - --tables $L/tree --hand $I/HAND.tsv --retail > out/retail.tsv 2> out/retail.err; cut -f2 out/retail.tsv | sort | uniq -c >> r12.log; grep -v 'EQUAL' out/retail.tsv | cut -c1-300 >> r12.log; tail -1 out/retail.err >> r12.log
for r in $(cat joined.txt); do cp joinobj/$r.new.obj jo/$r.obj; done; $K python3 $S/swarm/copiesonly.py joined.txt js js jo jo - - --tables $L/tree --hand $I/HAND.tsv --retail > out/retail_joined.tsv 2> out/rj.err; cut -f2 out/retail_joined.tsv | sort | uniq -c >> r12.log; grep -v 'EQUAL' out/retail_joined.tsv | cut -c1-300 >> r12.log; tail -1 out/rj.err >> r12.log
say unwind; $K bash -c "$D; python3 unwt.py" > unwt.log 2>&1 </dev/null; cat unwt.log >> r12.log
say tables; bash vt6b.sh > vt6.log 2>&1; tail -3 vt6.log >> r12.log
say 6b; cat ../tree/BASE > g.git/HEAD; bash chkt.sh > kitchk.log 2>&1 </dev/null; cut -c1-300 kitchk.log >> r12.log
say lists; nice -n 19 bash lists.sh > lists.log 2>&1; grep 'rc\|issing\|STOP\|changed,\|Traceback\|Error' lists.log | cut -c1-250 >> r12.log
say readers; flock $S/lanes/hdrcmp.lock $K bash readers3.sh C_NSOUND_2 n2 > readers.log 2>&1; cut -c1-1500 readers.log >> r12.log; sed -n 's/^rows that differ: //p' readers.log | tr ' ' '\n' | grep -o '[0-9a-f]\{8\}' | sort -u > rdlist.txt
echo "readers that are neither row nor joined: $(sort rows.txt joined.txt | comm -13 - rdlist.txt | tr '\n' ' ')" >> r12.log
$K bash -c "$D; cd $L; python3 d4/rdcmp.py n2 $L/n2/rdlist.txt" > rdcmp.log 2>&1; tail -1 rdcmp.log >> r12.log
say chkall; $K bash chkall.sh > chkall.log 2>&1 </dev/null; sed -n '/^== gained/,/^CHKALLDONE/p' chkall.log | cut -c1-260 >> r12.log
say scripts; for x in namepairs twicebody volat; do python3 $S/swarm/$x.py $I $L/tree >> r12.log 2>&1; done; python3 $S/swarm/outpairs.py $I >> r12.log 2>&1; python3 $S/swarm/tool/msvcpre.py C_NSOUND_2 $I >> r12.log 2>&1
echo "forbidden words: $(grep -rnE '__asm|\bnaked\b|\b_emit\b' $I/src $I/tests | wc -l)" >> r12.log
say end; echo R12DONE >> r12.log
