S=SCRATCH; L=$S/lanes/CD2; cd $L/nt2; I=../in/C_NTEXT_2; : > r6.log
cat ../tree/BASE > g.git/HEAD; bash chkt.sh > logs/kitchk.log 2>&1; grep 'VERDICT\|^0x\|clash rc' logs/kitchk.log | cut -c1-300 >> r6.log
bash $L/tools/vt6.sh C_NTEXT_2 nt2 > logs/vt6.log 2>&1; tail -1 logs/vt6.log >> r6.log
sed -i '/^005b1a43\|^005b1a8d\|^005cc6c0\|^006b6560\|^006f25a0\|^00748af0\|^00bdb8e0/d' tests.tsv
python3 $S/swarm/copiesonly.py rows.txt head src obj/h obj/n $I/CATALOG_EDITS.tsv tests.tsv --hand $I/HAND.tsv > co2.tsv 2> co2.err; cut -f2,3 co2.tsv | sort | uniq -c >> r6.log
python3 $S/swarm/copiesonly.py rows.txt head src obj/n obj/n - - --hand $I/HAND.tsv --retail > retail.tsv 2> retail.err; tail -1 retail.err >> r6.log; bash selm.sh | tail -1 >> r6.log; echo R6DONE >> r6.log
