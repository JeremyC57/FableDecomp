# r7.sh: all tests and their deliberate errors again, end word R7DONE
S=SCRATCH; L=$S/lanes/CD2; cd $L/nt2; : > r7.log; I=../in/C_NTEXT_2
flock -s $S/lanes/head4.lock flock $S/lanes/trial4.lock nice -n 19 bash run7.sh $(cat rows.txt) </dev/null > logs/tall.log 2>&1; grep -c 'PASS$' logs/tall.log >> r7.log; grep -v 'PASS$' logs/tall.log | cut -c1-300 >> r7.log; grep 'PASS$' logs/tall.log | awk '{print $1" PASS"}' > tests.tsv
(. ./env.sh; nice -n 19 python3 ctl3.py $(cat rows.txt)) > ctl.log 2>&1; tail -1 ctl.log >> r7.log
python3 $S/swarm/copiesonly.py rows.txt head src obj/h obj/n $I/CATALOG_EDITS.tsv tests.tsv --hand $I/HAND.tsv > co2.tsv 2> co2.err; cut -f2,3 co2.tsv | sort | uniq -c >> r7.log; echo R7DONE >> r7.log
