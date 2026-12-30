S=SCRATCH; export S L=$S/lanes/CD2; cd $L/x24; : > q3.log; H="flock -s $S/lanes/head4.lock"; K="flock $S/lanes/trial4.lock nice -n 19"; say(){ echo "== $* $(date +%H:%M)" >> q3.log; }
source $L/ht.sh; export S=SCRATCH L=SCRATCH/lanes/CD2; export FABLE_EXE; cd $L/x24
grep 'PASS$' rtall.log | awk '{print $1" PASS"}' | sort -u > tests.tsv; wc -l < tests.tsv >> q3.log
say fill; $H bash fill.sh > fill.log 2>&1; python3 expect.py >> fill.log 2>&1; grep "^77 rows\|in advance\|Trace" fill.log | cut -c1-300 >> q3.log
say copiesonly; python3 $S/swarm/copiesonly.py rows.txt head src obj/h obj/n ../in/C_NMIX_24/CATALOG_EDITS.tsv tests.tsv --hand ../in/C_NMIX_24/HAND.tsv > co.tsv 2> co.err; cut -f2,3 co.tsv | sort | uniq -c >> q3.log
python3 $S/swarm/copiesonly.py rows.txt head src obj/n obj/n - - --hand ../in/C_NMIX_24/HAND.tsv --retail > retail.tsv 2> retail.err; cut -f2 retail.tsv | sort | uniq -c >> q3.log; tail -1 retail.err >> q3.log
say try; bash mkst.sh; bash try.sh > try3.log 2>&1; tail -9 try3.log >> q3.log
say 6b; bash chkt.sh > kitchk.log 2>&1; cut -c1-300 kitchk.log >> q3.log
say 6bx; I=$L/in/C_NMIX_24X; rm -rf ${I:?}; cp -r $L/in/C_NMIX_24 $I; echo 0065b854 >> $I/rows.txt; sort -o $I/rows.txt $I/rows.txt; cp $S/lanes/CB3/in/C_NENGINE_1/src/0065b854.cpp $I/src/; cp j/o/ne1_0065b854.obj obj/n/0065b854.obj; cp $S/lanes/CB3/ne1/obj/h/0065b854.obj obj/h/; bash chktx.sh > kitchkx.log 2>&1; cut -c1-300 kitchkx.log >> q3.log; rm -f obj/n/0065b854.obj obj/h/0065b854.obj; rm -rf ${I:?} $L/qk/C_NMIX_24X $L/nv/vtp/C_NMIX_24X
say chkall; $H $K bash chkall.sh > chkall.log 2>&1; sed -n '/^== gained/,$p' chkall.log | cut -c1-260 >> q3.log
say vt6; bash $L/tools/vt6.sh C_NMIX_24 x24 > vt6.log 2>&1; tail -3 vt6.log >> q3.log
say headtry; $H $K bash $L/d4/headtry.sh x24 $(cat hb.sha) > headtry.log 2>&1; cd $L/x24; cat headtry.log >> q3.log; rm -rf hi
echo Q3DONE >> q3.log
