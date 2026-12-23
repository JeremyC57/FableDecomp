# mut.sh ADDR SED : the row's source with one change must make its test fail
source /opt/fable_lane/p9_b7/env2; B=/opt/fable_lane/p9_b7; export FABLE_ROOT=$B/hw; cd $B; a=$1; f=$(ls hw/rebuild/src/compiled/*/*/*_$a.cpp); u=${3:-$f}
sed "$2" $u > kr4/mut/$a.src.cpp; cmp -s $u kr4/mut/$a.src.cpp && echo "$a no change by $2"
sed "0,/src.compiled/s|\"../src/compiled/[^\"]*\"|\"$B/kr4/mut/$a.src.cpp\"|" kr4/p/${a}_test.cpp > kr4/mut/p/${a}_test.cpp
timeout 60 python3 tools2/tests_hw.py $B/kr4/mut $a 2>&1 | cut -c1-100 | while read l; do echo "$l   $2"; done
