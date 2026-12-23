# run.sh ADDR... : t/ADDR.cpp -> p/ADDR_test.cpp (path filled), then tests_hw
source /opt/fable_lane/p9_b7/env2; export FABLE_ROOT=/opt/fable_lane/p9_b7/hw; B=/opt/fable_lane/p9_b7; cd $B
for a in "$@"; do f=$(cd hw/rebuild/src/compiled; ls */*/*_$a.cpp); sed "s#__P__#$f#" kr4/t/$a.cpp > kr4/p/${a}_test.cpp; [ -f kr4/no/$a.obj ] || HW=$B/hw/ bash k30x/one.sh $a $B/kr4/no; done
timeout 110 python3 tools2/tests_hw.py $B/kr4 "$@" 2>&1 | cut -c1-900
