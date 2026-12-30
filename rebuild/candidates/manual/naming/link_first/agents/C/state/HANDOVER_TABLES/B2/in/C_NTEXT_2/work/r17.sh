# r17.sh: all checks of the texts on the lane's present head (after r16a.sh); end word R17DONE
S=SCRATCH; L=$S/lanes/CD2; cd $L/nt2; . ./env.sh; : > r17.log; I=../in/C_NTEXT_2; H="flock -s $S/lanes/head4.lock"; K="flock $S/lanes/trial4.lock nice -n 19"; say(){ echo "== $* $(date +%H:%M)" >> r17.log; }
say fill; python3 exp2.py | tail -1 >> r17.log; bash fill.sh > logs/fill.log 2>&1; head -4 logs/fill.log | cut -c1-200 >> r17.log; diff -rq src $I/src >> r17.log; diff -rq tests $I/tests >> r17.log; for f in $(cd hdr; find . -name '*.h'); do cmp hdr/$f $I/hdr/$(basename $f) >> r17.log; done
say tests; $H $K bash run7.sh $(cat own.lst) </dev/null > logs/tall.log 2>&1; grep -c 'PASS$' logs/tall.log >> r17.log; grep -v 'PASS$' logs/tall.log | cut -c1-300 >> r17.log
$H $K env SELFTOO=1 TD=$PWD/tmodel bash run7a.sh $(ls tmodel | sed 's/.cpp//') </dev/null > logs/tmodel.log 2>&1; cat logs/tmodel.log >> r17.log
( grep 'PASS$' logs/tall.log; grep PASS logs/tmodel.log ) | awk '{print $1" PASS"}' | sort -u > tests.tsv
say controls; for r in $(cat own.lst | xargs -n 12 | tr ' ' ,); do $K python3 ctl3.py $(echo $r | tr , ' '); done > ctl.log 2>&1; grep -vE '^[0-9a-f]{8} ' ctl.log | tail -12 >> r17.log; grep 'same bytes\|int3\|NOT CAUGHT\|NOT FOUND\|fails\|Error' ctl.log >> r17.log
say copiesonly; python3 $S/swarm/copiesonly.py rows.txt head src obj/h obj/n $I/CATALOG_EDITS.tsv tests.tsv --hand $I/HAND.tsv > co2.tsv 2> co2.err; cut -f2,3 co2.tsv | sort | uniq -c >> r17.log
python3 $S/swarm/copiesonly.py rows.txt head src obj/n obj/n - - --hand $I/HAND.tsv --retail > retail.tsv 2> retail.err; cut -f2 retail.tsv | sort | uniq -c >> r17.log; grep -v EQUAL retail.tsv | cut -c1-300 >> r17.log; tail -1 retail.err >> r17.log
say small checks; for t in "twicebody.py $I ../tree" "volat.py $I ../tree" "namepairs.py $I ../tree" "outpairs.py $L/in/C_NTEXT_2" "localdefs.py src"; do echo "-- $t" >> r17.log; $H python3 $S/swarm/$t 2>&1 | tail -12 | cut -c1-260 >> r17.log; done; python3 $S/swarm/localdefs.py src > out/ld_src.txt 2>&1
python3 $S/swarm/tool/inlpre.py C_NTEXT_2 $L/in/C_NTEXT_2 $L/readme_ntext2.md >> r17.log 2>&1; python3 $S/swarm/tool/msvcpre.py C_NTEXT_2 $L/in/C_NTEXT_2 >> r17.log 2>&1; python3 al2.py >> r17.log; python3 hg.py | tail -3 >> r17.log
say pdbraw; nice -n 19 python3 pdbraw.py C_NTEXT_2 nt2 > out/pdbraw.tsv 2>&1; cut -f2,3 out/pdbraw.tsv | sort | uniq -c >> r17.log
say chkall; $H $K bash chkall.sh > logs/chkall.log 2>&1; sed -n '/^== gained/,/^== pdbname/p' logs/chkall.log | cut -c1-260 >> r17.log
say 6b; cat ../tree/BASE > g.git/HEAD; bash chkt.sh > logs/kitchk.log 2>&1; grep 'VERDICT\|^0x\|clash rc' logs/kitchk.log | cut -c1-300 >> r17.log
say vt6; $H bash $L/tools/vt6.sh C_NTEXT_2 nt2 > logs/vt6.log 2>&1; tail -1 logs/vt6.log >> r17.log
say selection; bash selm.sh | tail -3 >> r17.log
say hdrold; bash $S/swarm/hdrold.sh C_NTEXT_2 >> r17.log; bash $S/swarm/newcommits.sh $(cat ../tree/BASE) $I >> r17.log 2>&1
echo "base $(cat ../tree/BASE) R17DONE $(date +%H:%M)" >> r17.log
