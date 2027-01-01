# tc1.sh ROW : compile the row's test alone and show the messages
K=$L/kit_C_STRONG_2C; T=$(ls $K/u/rebuild/tests/00/c1/*_$1_test.cpp); (cd $W; FABLE_HDR_OVERLAY=$K/u/rebuild/include FABLE_ROOT=$W FABLE_REPO=$W python3 -I -B tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $T $K/o/test.obj /EHsc /I$K/u/rebuild/tests/00/c1 2>&1 | sed 's/.*tests.00.c1.//' | head -${N:-25})
