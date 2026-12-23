# mc.sh KDIR : whole pre-build check batch
B=LANEROOT/p9_b7; cd $B; source env2; k=$1; SP=SCRATCH
nice -n 19 bash $SP/pc.sh $k > pc_m_$k.out 2>&1
nice -n 19 bash $k/homes.sh > $k/homes.log 2>&1
nice -n 19 python3 tools2/neq.py $B/$k > $k/neq.txt 2>&1
nice -n 19 python3 tools2/ucb.py $k > $k/ucb.out 2>&1
nice -n 19 python3 tools2/spl.py $k > $k/spl.out 2>&1
nice -n 19 python3 tools2/closes.py $k > $k/closes.out 2>&1
nice -n 19 python3 tools2/newmodels.py $k > $k/nm.out 2>&1
nice -n 19 bash LANEROOT/sr/vtpre.sh $B/$k > $k/vtpre.out 2>&1
nice -n 19 python3 tools2/nohomepre.py $k > $k/nohome.out 2>&1
nice -n 19 python3 tools2/pairmiss.py $k > $k/pm.out 2>&1
W=$B/hw nice -n 19 python3 tools2/tests_hw.py $B/$k $(cat $k/A.txt) > $k/tests.out 2>&1
nice -n 19 python3 tools2/handold.py $k > $k/ho.out 2>&1
echo "DONE $k" >> merge_checks.out
