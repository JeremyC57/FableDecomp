# onhead.sh SHA : C_NENGINE_1 on a new head: census and lane 4 move, own trees again, every check up to the build. Log ne1/onhead.log, end word ONHEADDONE
S=SCRATCH; X=$S/lanes/CD2/ne1; H=$1; [ ${#H} = 40 ] || exit 1
until grep -q 'LINEDONE\|STOP' $S/lanes/CB3/sh2/build_C_ONE_04.out; do sleep 10; done
bash $S/swarm/moveheads.sh $H c 4 | tail -2; while pgrep -f census/drv.py >/dev/null; do sleep 5; done; [ "$(cat $S/lanes/HEAD4)" = $H ] || { echo "STOP lane 4"; exit 1; }
sed -i -E "s/ H=[0-9a-f]{40}/ H=$H/" $X/env.sh; bash $X/mnt.sh down; rm -rf SCRATCH/lanes/CD2/ne1/ov; bash $X/mkbase.sh | tail -2; source $X/env.sh; cd $X
echo "== edit"; python3 -B edit.py; echo "== comp"; python3 -B comp.py | tail -2; echo "== pre"; bash pre.sh; cat ahead/log/PRE; echo "== retail"; bash retail.sh
echo "== tests"; bash tt.sh; NOCTL=1 python3 -B rt2.py $K $X/obj/n > out/tests.txt.new 2>&1; grep -c PASS out/tests.txt.new; grep -v PASS out/tests.txt.new | tail -4 | cut -c1-200
echo "== tables"; bash tabn.sh; bash pk5.sh; bash eqd.sh; bash vt.sh | tail -3
mkdir -p eqi; rm -rf $X/eqi/old $X/eqi/new; mkdir -p eqi/old eqi/new; cp -r $T/rebuild/include eqi/old/; cp -r $N/rebuild/include eqi/new/; echo "== header readers"; bash eq.sh; tail -2 out/equiv.out | cut -c1-200; wc -l < out/equiv.tsv
echo "== 6b"; flock $S/swarm/sixb.lock python3 -B run6b.py > out/run6b.out 2>&1; tail -4 out/run6b.out | cut -c1-400; cat out6b/OUTSIDE_COPIES.txt | cut -c1-200; echo "== 3d"; bash orphan3d.sh > out/orphan3d.out 2>&1; tail -5 out/orphan3d.out | cut -c1-200; echo ONHEADDONE
