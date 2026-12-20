#!/bin/bash
# try.sh SRC ADDR [extra flags] : grade one source (one.py) in the experiment tree $S/p9_b2/x (FABLE_ROOT); prints grade line
source "${B_ENV:?set B_ENV to the producer env file}"; export FABLE_ROOT=$S/p9_b2/x
src=$(realpath $1); a=$2; shift 2; w=$S/p9_b2/try/$(basename $src .cpp)_$a; rm -rf $w; mkdir -p $w; cd $FABLE_ROOT
timeout 400 nice -n 10 python3 -I -B $LT/pk_all/one.py $src $a $w "$@" > $w/out 2>&1
grep -m1 '^grade\|rror' $w/out | cut -c1-200; grep -c 'NEQ' $w/out | sed 's/^/NEQ lines: /'; echo "obj: $w/$a.obj"
