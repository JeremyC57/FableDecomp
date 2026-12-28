#!/bin/bash
# testmodel.sh FOLDER: which tests of FOLDER/all.lst are models, that is, link and pass WITHOUT the row's object (main 2026-12-28: the README says so). Needs a finished alltests.sh (FOLDER/tt2).
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; D=$L/v12/${1:?}; T=$S/wt_coord; TT=${TT:-$S/wt_cb4_t}; w=$S/cb1tmp/tm_$1; mkdir -p $w; m=; o=
for a in $(cat $D/all.lst); do if [ -f $D/test/$a.cpp ]; then f=$D/test/$a.cpp; else f=$(ls $T/rebuild/tests/${a:0:2}/${a:2:2}/*_${a}_test.cpp); fi
 p=$(grep -A8 "Address = '$a'" $T/rebuild/build_candidates.ps1 | grep -o "PassPattern = '[^']*'" | head -1 | cut -d"'" -f2); cp $f $w/X_${a}_test.cpp
 r=$(cd $TT; PASSTEXT="$p" FABLE_ROOT=$TT FABLE_REPO=$TT timeout 200 nice -n 12 python3 $L/t/onetest2.py $w/w $D/tt2/rebuild/include $w/X_${a}_test.cpp 2>&1)
 if echo "$r" | tail -n 1 | grep -q "PASS$"; then m="$m $a"; else echo "$r" | grep -q "LNK2019\|LNK2001\|unresolved" && o="$o $a" || o="$o $a?"; fi; done; rm -rf "$w"
echo "$1 models, pass without the object:$m"; echo "$1 link the row's object:$o"
