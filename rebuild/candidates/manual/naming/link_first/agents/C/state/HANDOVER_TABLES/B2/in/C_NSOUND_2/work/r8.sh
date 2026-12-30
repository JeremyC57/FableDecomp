# r8.sh: everything of C_NSOUND_2 that needs no build tree, on commit.txt plus the queue header of C_NTEXT_10. After remake.sh. End word R8DONE in r8.log
S=SCRATCH; L=$S/lanes/CD2; cd $L/n2; H="flock -s $S/lanes/head4.lock"; K="flock $S/lanes/trial4.lock nice -n 19"; : > r8.log; say(){ echo "== $* $(date +%H:%M)" >> r8.log; }
D="source $L/ht.sh >/dev/null 2>&1; S=$S; L=$L; export S L FABLE_EXE; cd $L/n2"
say run1 on $(cat commit.txt); $H $K bash run1.sh > run1.log 2>&1; grep -c 'EQUAL' run1.log >> r8.log; grep -c ' PASS' run1.log >> r8.log; grep -v 'EQUAL\| PASS\|^==\|warning C4' run1.log | cut -c1-250 >> r8.log
say objects unlike those before; for x in n h; do for r in $(cat rows.txt); do python3 cmpo.py obj/$x/$r.obj old57/o$x/$r.obj || echo "$x $r differs" >> r8.log; done; done
say controls; : > k1.log; split -l 7 rows.txt rk_; for f in rk_??; do NPL=6 $H $K python3 objmut.py $(cat $f) >> k1.log 2>&1 </dev/null; sleep 1; done; echo K1DONE >> k1.log; grep caught k1.log >> r8.log
$H $K bash noobj.sh > noobj.log 2>&1; cat noobj.log >> r8.log; $H $K bash hc/go.sh > hc/go.log 2>&1; cat hc/go.log >> r8.log
say joined; $H $K python3 join.py > join.log 2>&1; cat join.log >> r8.log
say fill; bash fill.sh > fill.log 2>&1; bash $L/tools/unwpar.sh C_NSOUND_2 >> fill.log 2>&1; grep '^[0-9]* rows\|joining\|NO LINE\|missing\|Error\|00c4b' fill.log | cut -c1-250 >> r8.log
say retail; I=$L/in/C_NSOUND_2; $K python3 $S/swarm/copiesonly.py rows.txt head src obj/n obj/n - - --hand $I/HAND.tsv --retail > out/r70.tsv 2> out/r70.err; cut -f2 out/r70.tsv | sort | uniq -c >> r8.log; grep -v 'EQUAL' out/r70.tsv | cut -c1-300 >> r8.log
mkdir -p jo; for r in $(cat joined.txt); do cp joinobj/$r.new.obj jo/$r.obj; done; $K python3 $S/swarm/copiesonly.py joined.txt js js jo jo - - --hand $I/HAND.tsv --retail > out/retail_joined.tsv 2> out/rj.err; cut -f2 out/retail_joined.tsv | sort | uniq -c >> r8.log; grep -v 'EQUAL' out/retail_joined.tsv | cut -c1-300 >> r8.log
say unwind; $H $K bash -c "$D; python3 unwt.py" > unwt.log 2>&1; cat unwt.log >> r8.log; $H $K bash -c "$D; python3 ehtry2.py" > ehtry.log 2>&1; tail -1 ehtry.log >> r8.log; grep -v 'PASS | PASS' ehtry.log | cut -c1-300 >> r8.log
say lists; $H nice -n 19 bash lists.sh > lists.log 2>&1; grep 'rc\|missing\|not in MODEL\|STOP\|changed,' lists.log | cut -c1-250 >> r8.log; $H nice -n 19 bash vt6b.sh > vt6.log 2>&1; tail -2 vt6.log >> r8.log
say chkall; $H $K bash chkall.sh > chkall.log 2>&1; sed -n '/^== gained/,/^== pdbname/p' chkall.log | cut -c1-260 >> r8.log
say 6b; cat ../tree/BASE > g.git/HEAD; bash chkt.sh > kitchk.log 2>&1; cut -c1-300 kitchk.log >> r8.log
say readers; $H flock $S/lanes/hdrcmp.lock $K bash readers3.sh C_NSOUND_2 n2 > readers.log 2>&1; cut -c1-1200 readers.log >> r8.log; sed -n 's/^rows that differ: //p' readers.log | tr ' ' '\n' | grep -o '[0-9a-f]\{8\}' | sort -u > rdlist.txt
$H $K bash -c "$D; cd $L; python3 d4/rdcmp.py n2 $L/n2/rdlist.txt" > rdcmp.log 2>&1; tail -1 rdcmp.log >> r8.log
say headtry; $H $K bash headtry2.sh n2 FullDecomp-B > headtry.log 2>&1; cat headtry.log >> r8.log
say base now $(cat ../tree/BASE) kit $(cat commit.txt); echo R8DONE >> r8.log
