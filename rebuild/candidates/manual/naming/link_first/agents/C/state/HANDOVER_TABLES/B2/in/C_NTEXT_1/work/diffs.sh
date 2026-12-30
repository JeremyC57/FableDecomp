D=SCRATCH/lanes/CB3/ord/C_NTEXT_1/rebuild
cd $D; find src tests -name '*.cpp' | sort | while read f; do diff -u SCRATCH/wt_cb3_t/rebuild/$f $f; done
