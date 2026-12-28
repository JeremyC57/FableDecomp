# inst.sh : the drafts into wt_cb2_h (trial tree); test.sh runs tst.py there
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; O=$L/r/C_EMPTYSCRIPT_1; cd $S/wt_cb2_h; cp $O/inc/engine/*.h rebuild/include/engine/
for a in 00ef87d0 00ef5cb0 00ef4320; do cp $O/e/$a.cpp $(git ls-files rebuild/src/compiled | grep "_$a.cpp$"); [ -f $O/et/$a.cpp ] && { t=$(git ls-files rebuild/tests | grep "_${a}_test.cpp$"); mkdir -p $(dirname $t); cp $O/et/$a.cpp $t; }; done; python3 $O/flg.py; git status --short | grep -v "^??"
