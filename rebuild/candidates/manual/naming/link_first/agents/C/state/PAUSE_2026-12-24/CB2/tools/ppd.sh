# ppd.sh ROW : preprocessed text difference of a row between W's include tree and the edited one of the last kiteq.sh
source ${CB2_ENV:-/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh}; cd $W; f=$(ls rebuild/src/compiled/*/*/*_$1.cpp); i=0
for t in $W/rebuild/include $L/c1f/eqk/n/include; do i=$((i+1)); cpp -P -fno-diagnostics-show-caret -nostdinc -undef -D_MSC_VER=1310 -D_M_IX86=600 -D_WIN32 -x c++ -I $t -I $S/stubinc_equiv $f 2>/dev/null > $L/c1f/ppx$i; done; diff $L/c1f/ppx1 $L/c1f/ppx2
