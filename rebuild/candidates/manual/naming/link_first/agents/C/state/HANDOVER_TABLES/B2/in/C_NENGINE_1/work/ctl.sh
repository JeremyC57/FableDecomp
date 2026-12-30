# ctl.sh : error controls of all rows with an own-object test, a few rows at a time so that the lock goes round. End word CTLDONE
source SCRATCH/lanes/CD2/ne1/env.sh; cd $X; : > out/ctl.log; for r in $(cat $I/rows.txt); do grep -q "^$r" $I/MODEL_TESTS.tsv && continue; flock $S/lanes/trial4.lock nice -n 19 python3 -B rt2.py $K $X/obj/n $r >> out/ctl.log 2>&1; done; echo CTLDONE >> out/ctl.log
