# r9.sh: after the cures of the check (006baa40, 00ae6c70 renamed; floor line out of three rows; enumerator 27; 0056e674; ctl3.py): everything again; readers only of engine/EGameEventType.h, the one header text that changed; end word R9DONE
S=SCRATCH; L=$S/lanes/CD2; cd $L/nt2; . ./env.sh; : > r9.log; I=../in/C_NTEXT_2; H="flock -s $S/lanes/head4.lock"; K="flock $S/lanes/trial4.lock nice -n 19"; say(){ echo "== $* $(date +%H:%M)" >> r9.log; }
say objects; $H $K python3 all.py 0056e674 006baa40 00ae6c70 0068b2e0 0068b7c0 00691130 >> r9.log 2>&1
say fill; bash fill.sh > logs/fill.log 2>&1; python3 expect.py > logs/expect.log 2>&1; tail -1 logs/expect.log | cut -c1-200 >> r9.log; bash fill.sh > logs/fill.log 2>&1; head -4 logs/fill.log | cut -c1-200 >> r9.log; diff -rq src $I/src >> r9.log; diff -rq tests $I/tests >> r9.log
say tests; $H $K bash run7.sh $(cat rows.txt) </dev/null > logs/tall.log 2>&1; grep -c 'PASS$' logs/tall.log >> r9.log; grep -v 'PASS$' logs/tall.log | cut -c1-300 >> r9.log; grep 'PASS$' logs/tall.log | awk '{print $1" PASS"}' > tests.tsv
nice -n 19 python3 ctl3.py $(cat rows.txt) > ctl.log 2>&1; tail -1 ctl.log >> r9.log; grep 'same bytes\|int3\|NOT CAUGHT\|NOT FOUND\|fails\|Error' ctl.log >> r9.log
say copiesonly; python3 $S/swarm/copiesonly.py rows.txt head src obj/h obj/n $I/CATALOG_EDITS.tsv tests.tsv --hand $I/HAND.tsv > co2.tsv 2> co2.err; cut -f2,3 co2.tsv | sort | uniq -c >> r9.log
python3 $S/swarm/copiesonly.py rows.txt head src obj/n obj/n - - --hand $I/HAND.tsv --retail > retail.tsv 2> retail.err; tail -1 retail.err >> r9.log
say small checks; for t in "twicebody.py $I ../tree" "volat.py $I ../tree" "namepairs.py $I ../tree" "localdefs.py src"; do echo "-- $t" >> r9.log; python3 $S/swarm/$t 2>&1 | tail -12 | cut -c1-260 >> r9.log; done; python3 $S/swarm/localdefs.py src > out/ld_src.txt 2>&1
say pdbraw; nice -n 19 python3 pdbraw.py C_NTEXT_2 nt2 > out/pdbraw.tsv 2>&1; cut -f2,3 out/pdbraw.tsv | sort | uniq -c >> r9.log
say chkall; $H $K bash chkall.sh > logs/chkall.log 2>&1; sed -n '/^== gained/,$p' logs/chkall.log | cut -c1-260 >> r9.log
say 6b; cat ../tree/BASE > g.git/HEAD; bash chkt.sh > logs/kitchk.log 2>&1; grep 'VERDICT\|^0x\|clash rc' logs/kitchk.log | cut -c1-300 >> r9.log
say vt6; bash $L/tools/vt6.sh C_NTEXT_2 nt2 > logs/vt6.log 2>&1; tail -1 logs/vt6.log >> r9.log
say selection; bash selm.sh | tail -3 >> r9.log
say readers of EGameEventType.h; mkdir -p out/eg/engine; cp hdr/engine/EGameEventType.h out/eg/; cp hdr/engine/EGameEventType.h out/eg/engine/; cat > rd3.sh <<'X'
A=$PWD; cd ../tree; INCW=$PWD python3 $L/tools/inctest.py $A/out/eg /dev/null $A/out/inc_eg.txt; wc -l < $A/out/inc_eg.txt
python3 tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/equiv_check.py $PWD/rebuild/include $A/t/rebuild/include $A/out/eq3.tsv $A/out/inc_eg.txt | tail -1 | cut -c1-200; echo "rows that differ: $(cut -f1 $A/out/eq3.tsv | sort -u | tr '\n' ' ')"
X
flock $S/lanes/hdrcmp.lock $H nice -n 19 bash rd3.sh > logs/readers3.log 2>&1; cut -c1-300 logs/readers3.log >> r9.log; echo "R9DONE $(date +%H:%M)" >> r9.log
