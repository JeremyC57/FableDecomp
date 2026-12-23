source /opt/fable_lane/p9_b7/env2; B=/opt/fable_lane/p9_b7; export FABLE_ROOT=$B/hw; cd $B; for a in 00c2e8d0 00c2e960 00c2ecd0 00c2ed20 00c2eba0; do cp ksu/g/$a/$a.obj ksu/no/; done
timeout 100 python3 tools2/tests_hw.py $B/ksu 00c2e8d0 00c2e960 00c2ecd0 00c2ed20 00c2eba0; sed "s#(sys.argv\[1\])#(sys.argv[1])#" kch/test1.py > ksu/test1.py; python3 ksu/test1.py $B/ksu 00c2e0a0
