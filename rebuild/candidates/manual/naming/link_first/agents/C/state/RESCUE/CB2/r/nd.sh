# nd.sh KIT.. : newdef on the trial objects (thin rows: the object of their parent), HEAD tree wt_cb2_h, under trial.lock; result r/KIT/nd.txt
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; . $L/e.sh; export L FABLE_EXE
for K in "$@"; do R=$L/r/$K; O=$R/ndo; mkdir -p $O; rm -f $O/*.obj
 for a in $(cat $R/in.txt); do p=$(grep -h '^#include "\.\./src/compiled' $R/e/$a.cpp | grep -oE '[0-9a-f]{8}\.cpp' | cut -c1-8); o=$R/e/$a.obj; [ -n "$p" ] && [ -f $R/e/$p.obj ] && o=$R/e/$p.obj; ln -sf $o $O/$a.new.obj; done
 cd $S/wt_cb2_h; flock $S/lanes/trial.lock nice -n 19 python3 $L/tools/newdef.py --objs $O --rows $R/in.txt --src $R/e --out $R/ndout --tree $S/wt_cb2_h > $R/nd.txt 2>&1; tail -1 $R/nd.txt; done; echo ND_DONE
