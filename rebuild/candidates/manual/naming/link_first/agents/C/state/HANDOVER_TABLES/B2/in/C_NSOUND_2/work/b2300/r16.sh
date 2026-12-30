# r16.sh: what depends on 00c4be80 and the queue header, and the steps that r9.sh had left, after FABLE_RETAIL_PKCQUEUE_NOVTABLE. End word R16DONE
S=SCRATCH; L=$S/lanes/CD2; cd $L/n2; H="flock -s $S/lanes/head4.lock"; K="flock $S/lanes/trial4.lock nice -n 19"; : > r16.log; say(){ echo "== $* $(date +%H:%M)" >> r16.log; }
D="source $L/ht.sh >/dev/null 2>&1; S=$S; L=$L; export S L FABLE_EXE; cd $L/n2"
say run1 on $(cat commit.txt); $H $K bash run1.sh > run1.log 2>&1; grep -c "EQUAL" run1.log >> r16.log; grep -c " PASS" run1.log >> r16.log
say objects unlike those before 29 December, 11:50; for x in n h; do for r in $(cat rows.txt); do [ -f obj.b7/$x/$r.obj ] || { echo "$x $r new" >> r16.log; continue; }; python3 cmpo.py obj/$x/$r.obj obj.b7/$x/$r.obj || echo "$x $r differs" >> r16.log; done; done
say fill; bash fill.sh > fill.log 2>&1; bash $L/tools/unwpar.sh C_NSOUND_2 >> fill.log 2>&1; grep '^[0-9]* rows\|joining\|NO LINE\|missing\|Error\|00c4b' fill.log | cut -c1-250 >> r16.log
say retail; I=$L/in/C_NSOUND_2; $K python3 $S/swarm/copiesonly.py rows.txt head src obj/n obj/n - - --hand $I/HAND.tsv --retail > out/r70.tsv 2> out/r70.err; cut -f2 out/r70.tsv | sort | uniq -c >> r16.log; grep -v 'EQUAL' out/r70.tsv | cut -c1-300 >> r16.log
say lists; $H nice -n 19 bash lists.sh > lists.log 2>&1; grep 'rc\|missing\|not in MODEL\|STOP\|changed,' lists.log | cut -c1-250 >> r16.log; $H nice -n 19 bash vt6b.sh > vt6.log 2>&1; tail -2 vt6.log >> r16.log
say chkall; $H $K bash chkall.sh > chkall.log 2>&1; sed -n '/^== gained/,/^== pdbname/p' chkall.log | cut -c1-260 >> r16.log
say 6b; cat ../tree/BASE > g.git/HEAD; bash chkt.sh > kitchk.log 2>&1; cut -c1-300 kitchk.log >> r16.log
say readers; $H flock $S/lanes/hdrcmp.lock $K bash readers3.sh C_NSOUND_2 n2 > readers.log 2>&1; cut -c1-1200 readers.log >> r16.log; sed -n 's/^rows that differ: //p' readers.log | tr ' ' '\n' | grep -o '[0-9a-f]\{8\}' | sort -u > rdlist.txt
$H $K bash -c "$D; cd $L; python3 d4/rdcmp.py n2 $L/n2/rdlist.txt" > rdcmp.log 2>&1; tail -1 rdcmp.log >> r16.log
say headtry; $H $K bash headtry2.sh n2 FullDecomp-B > headtry.log 2>&1; cat headtry.log >> r16.log
say base now $(cat ../tree/BASE) kit $(cat commit.txt); python3 $S/swarm/namepairs.py $L/in/C_NSOUND_2 $L/tree >> r16.log 2>&1; python3 $S/swarm/twicebody.py $L/in/C_NSOUND_2 $L/tree >> r16.log 2>&1; echo R16DONE >> r16.log
