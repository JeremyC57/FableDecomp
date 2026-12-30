# r10.sh: after the homes 00ae4ea0 and 00ae4ee0 joined (order of 13:32) and CParticleConstraintDebugLine went into its header: everything again; end word R10DONE
S=SCRATCH; L=$S/lanes/CD2; cd $L/nt2; . ./env.sh; : > r10.log; I=../in/C_NTEXT_2; H="flock -s $S/lanes/head4.lock"; K="flock $S/lanes/trial4.lock nice -n 19"; say(){ echo "== $* $(date +%H:%M)" >> r10.log; }
say objects; $H $K python3 all.py 00ae4ea0 00ae4ee0 00ae6c70 >> r10.log 2>&1; ls obj/n/*.obj obj/h/*.obj | wc -l >> r10.log
say fill; . ./env.sh; bash fill.sh > logs/fill.log 2>&1; python3 expect.py > logs/expect.log 2>&1; tail -1 logs/expect.log | cut -c1-200 >> r10.log; bash fill.sh > logs/fill.log 2>&1; head -4 logs/fill.log | cut -c1-200 >> r10.log; diff -rq src $I/src >> r10.log; diff -rq tests $I/tests >> r10.log
say tests; $H $K bash run7.sh $(cat rows.txt) </dev/null > logs/tall.log 2>&1; grep -c 'PASS$' logs/tall.log >> r10.log; grep -v 'PASS$' logs/tall.log | cut -c1-300 >> r10.log; grep 'PASS$' logs/tall.log | awk '{print $1" PASS"}' > tests.tsv
nice -n 19 python3 ctl3.py $(cat rows.txt) > ctl.log 2>&1; tail -1 ctl.log >> r10.log; grep 'same bytes\|int3\|NOT CAUGHT\|NOT FOUND\|fails\|Error' ctl.log >> r10.log
say copiesonly; python3 $S/swarm/copiesonly.py rows.txt head src obj/h obj/n $I/CATALOG_EDITS.tsv tests.tsv --hand $I/HAND.tsv > co2.tsv 2> co2.err; cut -f2,3 co2.tsv | sort | uniq -c >> r10.log
python3 $S/swarm/copiesonly.py rows.txt head src obj/n obj/n - - --hand $I/HAND.tsv --retail > retail.tsv 2> retail.err; tail -1 retail.err >> r10.log
say small checks; for t in "twicebody.py $I $S/wt_cb3_t" "volat.py $I $S/wt_cb3_t" "namepairs.py $I $S/wt_cb3_t" "namepairs.py $I ../tree" "localdefs.py src"; do echo "-- $t" >> r10.log; python3 $S/swarm/$t 2>&1 | tail -12 | cut -c1-260 >> r10.log; done; python3 $S/swarm/localdefs.py src > out/ld_src.txt 2>&1
say pdbraw; nice -n 19 python3 pdbraw.py C_NTEXT_2 nt2 > out/pdbraw.tsv 2>&1; cut -f2,3 out/pdbraw.tsv | sort | uniq -c >> r10.log
say chkall; $H $K bash chkall.sh > logs/chkall.log 2>&1; sed -n '/^== gained/,$p' logs/chkall.log | cut -c1-260 >> r10.log
say 6b; cat ../tree/BASE > g.git/HEAD; bash chkt.sh > logs/kitchk.log 2>&1; grep 'VERDICT\|^0x\|clash rc' logs/kitchk.log | cut -c1-300 >> r10.log
say vt6; bash $L/tools/vt6.sh C_NTEXT_2 nt2 > logs/vt6.log 2>&1; tail -1 logs/vt6.log >> r10.log
say selection; bash selm.sh | tail -3 >> r10.log
say readers of engine/CParticleConstraintDebugLine.h; for t in "$PWD/../tree"; do grep -rl 'CParticleConstraintDebugLine' $t/rebuild/src/compiled $t/rebuild/tests $t/rebuild/include | wc -l >> r10.log; done; git -C /home/user/FableDecomp grep -l CParticleConstraintDebugLine $(cat newhead/HEAD) -- rebuild/src rebuild/tests rebuild/include | wc -l >> r10.log; echo "R10DONE $(date +%H:%M)" >> r10.log
