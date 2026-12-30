S=SCRATCH; export S L=$S/lanes/CD2; cd $L/x24; : > q.log; H="flock -s $S/lanes/head4.lock"; K="flock $S/lanes/trial4.lock nice -n 19"; say(){ echo "== $* $(date +%H:%M)" >> q.log; }
source $L/ht.sh; export S=SCRATCH L=SCRATCH/lanes/CD2; export FABLE_EXE; cd $L/x24
while ! grep -q BGDONE trim.log; do sleep 5; done
say objects; (cd $L; bash tools/ovsrc.sh $L/x24); $H $K python3 all.py > all.log 2>&1; grep -vc ' EQUAL' all.log >> q.log; ls obj/n | grep -c 'obj$' >> q.log
say try; bash mkst.sh; bash try.sh > try3.log 2>&1; tail -9 try3.log >> q.log
say tests; python3 gent.py > gent.log 2>&1; T=$(cat rows.txt); $H $K timeout 900 bash run7.sh $T </dev/null > rtall.log 2>&1; grep -c 'PASS$' rtall.log >> q.log; grep -v 'PASS$' rtall.log | cut -c1-300 >> q.log; grep 'PASS$' rtall.log | awk '{print $1" PASS"}' | sort -u > tests.tsv
say fill; $H bash fill.sh > fill.log 2>&1; head -1 fill.log >> q.log; ls $L/in/C_NMIX_24/tests | wc -l >> q.log
say copiesonly; python3 $S/swarm/copiesonly.py rows.txt head src obj/h obj/n ../in/C_NMIX_24/CATALOG_EDITS.tsv tests.tsv --hand ../in/C_NMIX_24/HAND.tsv > co.tsv 2> co.err; cut -f2,3 co.tsv | sort | uniq -c >> q.log
python3 $S/swarm/copiesonly.py rows.txt head src obj/n obj/n - - --hand ../in/C_NMIX_24/HAND.tsv --retail > retail.tsv 2> retail.err; cut -f2 retail.tsv | sort | uniq -c >> q.log; tail -1 retail.err >> q.log
say 6b; bash chkt.sh > kitchk.log 2>&1; cut -c1-300 kitchk.log >> q.log
say chkall; $H $K bash chkall.sh > chkall.log 2>&1; sed -n '/^== gained/,/^== pdbname/p' chkall.log | cut -c1-260 >> q.log
say vt6; bash $L/tools/vt6.sh C_NMIX_24 x24 > vt6.log 2>&1; tail -3 vt6.log >> q.log
say headtry; $H $K bash $L/d4/headtry.sh x24 $(cat hb.sha) > headtry.log 2>&1; cd $L/x24; cat headtry.log >> q.log; rm -rf hi
say controls; bash ctl.sh; grep 'NOT\|caught\|NO TEST\|no place\|noticed' ctl.log >> q.log
echo QDONE >> q.log
