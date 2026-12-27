# runt.sh ADDR...: compile, link and run the tests of the draft against the draft headers and rows
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; D=$L/v12/ct; H=$(ls -d $L/v12/kt/head_*)
I=$D/tt/rebuild; mkdir -p $I/src $D/tw; rm -rf $I/include $I/src/compiled; cp -rs $H/rebuild/include $I/include; cp -rsf $D/inc/. $I/include/; cp -rL $D/src/compiled $I/src/compiled
cd $S/wt_cb4; for a in "$@"; do P=$(grep "^$a" $D/pass.tsv | cut -f2); sed "s/$P/${a}_TEST PASS/" $D/oldtest/${a}.cpp > $D/tw/X_${a}_test.cpp; FABLE_ROOT=$S/wt_cb4 FABLE_REPO=$S/wt_cb4 timeout 100 python3 $L/t/onetest.py $D/tw/w $I/include $D/tw/X_${a}_test.cpp 2>&1 | cut -c1-600; done
