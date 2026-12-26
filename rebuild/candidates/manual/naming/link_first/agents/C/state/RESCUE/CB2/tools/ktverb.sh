# ktverb.sh KIT ROW.. : the tests of the last ktest.sh run again with the messages of compiler and linker (own diagnostic copy of kit_tests.py); output r/KIT/ktv.txt
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh; K=$1; shift; cd $S/wt_cb2_g; FABLE_ROOT=$S/wt_cb2_g W=$S/wt_cb2_g S=$L/kt nice -n 8 python3 $L/tmp/kt_verbose.py $K "$@" > $L/r/$K/ktv.txt 2>&1
