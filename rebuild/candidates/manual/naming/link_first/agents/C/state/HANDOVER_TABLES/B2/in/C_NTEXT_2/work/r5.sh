# r5.sh: the checks of the kit without tests, end word R5DONE
S=SCRATCH; L=$S/lanes/CD2; cd $L/nt2; : > r5.log; H="flock -s $S/lanes/head4.lock"; K="flock $S/lanes/trial4.lock nice -n 19"; say(){ echo "== $* $(date +%H:%M)" >> r5.log; }; I=../in/C_NTEXT_2
cp cure/0*.cpp src/; bash mkhdr.sh >> r5.log
say objects on $(cat commit.txt); $H $K bash allobj.sh > logs/allobj2.log 2>&1; cat logs/allobj2.log >> r5.log; grep -v EQUAL out/all.txt | cut -c1-200 >> r5.log
say fill; bash fill.sh > logs/fill.log 2>&1; head -4 logs/fill.log | cut -c1-200 >> r5.log; tail -2 logs/fill.log | cut -c1-200 >> r5.log; python3 hg.py > logs/hg.log 2>&1; tail -1 logs/hg.log | cut -c1-200 >> r5.log
python3 expect.py | tail -1 >> r5.log; bash fill.sh > logs/fill.log 2>&1
say tests; $H $K bash run7.sh $(cat rows.txt) </dev/null > logs/tall.log 2>&1; grep -c 'PASS$' logs/tall.log >> r5.log; grep -v 'PASS$' logs/tall.log | cut -c1-300 >> r5.log; grep 'PASS$' logs/tall.log | awk '{print $1" PASS"}' > tests.tsv
(. ./env.sh; nice -n 19 python3 ctl3.py $(cat rows.txt)) > ctl.log 2>&1; tail -1 ctl.log >> r5.log
say copiesonly; T=tests.tsv; python3 $S/swarm/copiesonly.py rows.txt head src obj/h obj/n $I/CATALOG_EDITS.tsv $T --hand $I/HAND.tsv > co2.tsv 2> co2.err; cut -f2,3 co2.tsv | sort | uniq -c >> r5.log
python3 $S/swarm/copiesonly.py rows.txt head src obj/n obj/n - - --hand $I/HAND.tsv --retail > retail.tsv 2> retail.err; cut -f2 retail.tsv | sort | uniq -c >> r5.log; tail -2 retail.err >> r5.log
say chkall; $H $K bash chkall.sh > logs/chkall.log 2>&1; sed -n '/^== gained/,/^== pdbname/p' logs/chkall.log | cut -c1-260 >> r5.log
say 6b; cat ../tree/BASE > g.git/HEAD; bash chkt.sh > logs/kitchk.log 2>&1; grep 'VERDICT\|^0x\|clash rc' logs/kitchk.log | cut -c1-300 >> r5.log
say vt6; bash $L/tools/vt6.sh C_NTEXT_2 nt2 > logs/vt6.log 2>&1; tail -3 logs/vt6.log >> r5.log
say readers; flock $S/lanes/hdrcmp.lock $H nice -n 19 bash $L/d4/readers2.sh C_NTEXT_2 nt2 > logs/readers.log 2>&1; cut -c1-200 logs/readers.log >> r5.log
echo R5DONE >> r5.log
