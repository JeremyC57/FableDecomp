source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; B=$L/blt; cd $B; export FABLE_ROOT=$B FABLE_REPO=$B PYTHONPATH=$L/t W=$B EQJ=1
nice python3 $L/t/eqall2.py $(cat $L/v12/blk/rows_own.txt) > $L/v12/blt.eq 2>&1; mkdir -p $L/v12/blo; rm -f $L/v12/blo/*; for a in $(cat $L/v12/blk/rows_own.txt); do cp $L/v12/cx/$a.obj $L/v12/blo/; done
nice python3 $L/t/usedcopies.py $L/v12/blo $L/v12/blk/rows_own.txt > $L/v12/blt.used 2>&1; python3 $S/r2/names/mk.py chk $L/v12/blo/*.obj > $L/v12/blt.mk 2>&1; echo END >> $L/v12/blt.eq
