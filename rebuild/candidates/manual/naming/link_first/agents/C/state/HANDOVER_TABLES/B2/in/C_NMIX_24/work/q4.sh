S=SCRATCH; export S L=$S/lanes/CD2; cd $L/x24; : > q4.log; H="flock -s $S/lanes/head4.lock"; K="flock $S/lanes/trial4.lock nice -n 19"; say(){ echo "== $* $(date +%H:%M)" >> q4.log; }
source $L/ht.sh; export S=SCRATCH L=SCRATCH/lanes/CD2; export FABLE_EXE; cd $L/x24
bash ../tools/ovsrc.sh $L/x24; python3 gent.py $(cat rows.txt) > gent.log 2>&1
say objects+tests; $H $K bash cu.sh > cu.log 2>&1; cat cu.log >> q4.log
grep 'PASS$' rtall.log | awk '{print $1" PASS"}' | sort -u > tests.tsv; wc -l < tests.tsv >> q4.log
say fill; $H bash fill.sh > fill.log 2>&1; python3 expect.py >> fill.log 2>&1; grep "^77 rows\|in advance\|Trace" fill.log | cut -c1-300 >> q4.log
say copiesonly; python3 $S/swarm/copiesonly.py rows.txt head src obj/h obj/n ../in/C_NMIX_24/CATALOG_EDITS.tsv tests.tsv --hand ../in/C_NMIX_24/HAND.tsv > co.tsv 2> co.err; cut -f2,3 co.tsv | sort | uniq -c >> q4.log
python3 $S/swarm/copiesonly.py rows.txt head src obj/n obj/n - - --hand ../in/C_NMIX_24/HAND.tsv --retail > retail.tsv 2> retail.err; cut -f2 retail.tsv | sort | uniq -c >> q4.log; tail -1 retail.err >> q4.log
for x in "namepairs.py $L/in/C_NMIX_24 $L/tree" "twicebody.py $L/in/C_NMIX_24 $L/tree" "volat.py $L/in/C_NMIX_24 $L/tree"; do python3 $S/swarm/$x | tail -1 >> q4.log; done; python3 $S/swarm/localdefs.py src > localdefs.txt; tail -1 localdefs.txt >> q4.log
echo Q4DONE >> q4.log
