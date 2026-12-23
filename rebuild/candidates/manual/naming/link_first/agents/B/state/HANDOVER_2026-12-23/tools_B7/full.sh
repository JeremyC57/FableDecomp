#!/bin/bash
# full.sh KDIR KIT [rb args] : FullDecomp fetched, census, apply, rb, kitfin, moves -> MOVES.tsv + rmoves (README must hold __NM__/__MOVES__), kitfin, after.sh. Stops on any failure.
source LANEROOT/p9_b7/env2; B=$S/p9_b7; K=$1; N=$2; shift 2; cd $W; git reset -q --hard; git clean -fdq -- rebuild/src rebuild/tests rebuild/include; git fetch -q origin FullDecomp; [ -n "$STAY" ] || git checkout -q --detach origin/FullDecomp; git log -1 --format='base %h'
bash $B/tools2/cens.sh $K | tail -1; python3 $K/apply.py || { echo FULL_STOP apply; exit 1; }
[ -z "$PRE" ] || eval "$PRE" || { echo FULL_STOP pre; exit 1; }
BASEH=$(git rev-parse HEAD); if [ -s $K/flags.tsv ]; then python3 $B/tools2/flags_commit.py $K $N || { echo FULL_STOP flags; exit 1; }; fi   # main, 2026-12-22: CompilerFlags of CATALOG_EDITS.tsv in the throwaway commit
 if [ -s $K/newhdr.txt ]; then [ "$(git remote get-url --push origin)" = no_push ] || { echo FULL_STOP push address; exit 1; }   # main, 2026-12-22: one throwaway commit with only the new headers (never pushed or merged), dropped after the build
 for h in $(cat $K/newhdr.txt); do git cat-file -e HEAD:$h 2>/dev/null && { echo "FULL_STOP $h is on FullDecomp"; exit 1; }; git add -- $h || exit 1; done; git -c user.name=b7 -c user.email=b7@localhost commit -q -m "THROWAWAY (never pushed): new headers of $N" || exit 1; echo "throwaway $(git log -1 --format=%h) on $BASEH"; fi
bash $B/tools2/rb.sh $K $N "$@" > $K/rb.out 2>&1; cut -c1-300 $K/rb.out | tail -5; n=$(ls $K/p/*.cpp | grep -vc _test); d=$(for f in $(ls $K/p/*.cpp | grep -v _test); do h=$(git ls-tree -r --name-only $BASEH rebuild/src/compiled | grep "_$(basename $f)$"); [ -n "$h" ] && git show $BASEH:$h | cmp -s - $f && echo 1; done | wc -l); v=$(sed -n "s/^build: \([0-9]*\) rows proven.*, 0 lines left.*/\1/p" $K/rb.out); x=$(cut -f1 $K/out/_work/EQUIV.tsv 2>/dev/null | sort -u | while read a; do [ -f $K/p/$a.cpp ] || echo $a; done | wc -l); [ $x -eq 0 ] || echo "rows reached by a header or a file and not in p/: $x"; [ -n "$v" ] && [ $v -le $((n+x)) ] && [ $v -ge $((n-d)) ] || { git reset -q --soft $BASEH; git reset -q; echo FULL_STOP build; exit 1; }
[ "$(git rev-parse HEAD)" = $BASEH ] || { git reset -q --soft $BASEH; git reset -q; echo "throwaway dropped, HEAD $(git log -1 --format=%h)"; }
[ ! -s $K/VT_ACCEPT.tsv ] || cp $K/VT_ACCEPT.tsv $K/out/VT_ACCEPT.tsv
[ ! -s $K/postbuild.py ] || python3 $K/postbuild.py
bash $B/tools2/vtpre.sh $K || { echo FULL_STOP vtpre; exit 1; }
python3 $B/tools2/kitfin.py $K $N > $K/kitfin.out 2>&1; tail -1 $K/kitfin.out; bash $B/tools2/moves.sh $FABLE_KITS_OUT/$N > $K/moves.out 2>&1; m=$(grep misses $B/_mv/apply.log | head -1); echo "$m"; [ -s $FABLE_KITS_OUT/$N/TABLE_CHANGES.tsv ] && ! echo "$m" | grep -q "misses 0" && { echo FULL_STOP moves; exit 1; }
sed -n '/^address	from/,$p' $K/moves.out > $K/MOVES.tsv; [ ! -s $K/moves_fix.sed ] || sed -i -f $K/moves_fix.sed $K/MOVES.tsv; cat $K/MOVES.tsv; python3 $B/tools2/rmoves.py $K || { echo FULL_STOP rmoves; exit 1; }; python3 $B/tools2/kitfin.py $K $N 2>&1 | tail -1
bash $B/tools2/after.sh $K $N
