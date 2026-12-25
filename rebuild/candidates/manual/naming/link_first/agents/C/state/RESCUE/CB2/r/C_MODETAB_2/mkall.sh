# mkall.sh : texts of the kit from mk8.py, then addsize.py; files that did not change keep their time
N=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_MODETAB_2; rm -rf $N/bak; mkdir $N/bak; cp -a $N/e $N/inc $N/et $N/bak/
python3 $N/mk8.py && python3 $N/../addsize.py C_MODETAB_2 | cut -c1-60
for d in e inc et; do (cd $N/$d; find . -type f ! -name '*.obj' | while read f; do [ -f $N/bak/$d/$f ] && { cmp -s $f $N/bak/$d/$f && touch -r $N/bak/$d/$f $f || echo "changed $d/$f"; }; done); done
