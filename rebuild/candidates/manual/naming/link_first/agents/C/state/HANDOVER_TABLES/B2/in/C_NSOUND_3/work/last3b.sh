# last3.sh: all checks of C_NSOUND_3 again after the last pass. Log last3.log, end word LAST3DONE
S=SCRATCH; L=$S/lanes/CD2; cd $L/n3; H="flock -s $S/lanes/head4.lock"; K="flock $S/lanes/trial4.lock nice -n 19"; : > last3.log; say(){ echo "== $* $(date +%H:%M)" >> last3.log; }
say readers; $H flock $S/lanes/hdrcmp.lock $K bash readers.sh > readers.log 2>&1; tail -4 readers.log | cut -c1-300 >> last3.log
grep -vxFf rows.txt out/join.txt > joined.new; diff joined.txt joined.new >> last3.log; cp joined.new joined.txt; wc -l < joined.txt >> last3.log
say r1; $H $K bash r1.sh; grep -c EQUAL run1.log >> last3.log; grep -v 'EQUAL\|^GODONE\|warning' run1.log | cut -c1-200 | head -20 >> last3.log; grep -v ' PASS' tests.log | cut -c1-200 | head >> last3.log
say fin1; $K bash fin1.sh; for f in fill chkall lists co join exe286 vt6 oldw; do echo "-- $f" >> last3.log; tail -4 $f.log | cut -c1-260 >> last3.log; done
(tr ' ' '\n' < out/unwkeep; cat joined.txt) > out/jt.txt; say j2; rm -f rt/p/done; $H $K bash j2.sh; tail -4 unwt.log | cut -c1-200 >> last3.log; tail -3 noobj.log | cut -c1-200 >> last3.log
say k3 left out: objects and tests are those of k1.log
say end; echo LAST3DONE >> last3.log
