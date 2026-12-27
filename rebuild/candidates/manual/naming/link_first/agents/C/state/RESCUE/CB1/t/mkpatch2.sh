#!/bin/bash
# mkpatch2.sh KIT LST DIR HEADERS...: like mkpatch.sh, but without touching W: files of DIR/{src,test,inc/engine} against origin/FullDecomp-C through a temporary index and folder -> k/KIT.patch
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=$1; LST=$2; D=$3; shift 3; cd $W; O=$(git rev-parse ${BASEREF:-origin/FullDecomp-C}); T=$L/pm/p2_$N; rm -rf "${L:?}/pm/p2_$N"; mkdir -p $T; P=$T.lst; : > $P
git ls-tree -r --name-only $O rebuild/src/compiled rebuild/tests > $T.all
put() { mkdir -p $T/$(dirname $2); if git show $O:$2 | grep -q $'\r'; then sed 's/\r$//; s/$/\r/' $1 > $T/$2; else sed 's/\r$//' $1 > $T/$2; fi; echo $2 >> $P; }
for a in $(cat $LST); do put $D/src/$a.cpp $(grep "src/compiled/.*$a\.cpp$" $T.all); [ -f $D/test/$a.cpp ] && put $D/test/$a.cpp $(grep "tests/.*${a}_test\.cpp$" $T.all); done
for h in "$@"; do put $D/inc/$h rebuild/include/$h; done
export GIT_INDEX_FILE=$T.idx; git read-tree $O; git --work-tree=$T diff -- $(cat $P) > $L/k/$N.patch; git --work-tree=$T diff --stat -- $(cat $P) | tail -n 30; rm -rf "${L:?}/pm/p2_$N" $T.idx $T.all $T.lst
