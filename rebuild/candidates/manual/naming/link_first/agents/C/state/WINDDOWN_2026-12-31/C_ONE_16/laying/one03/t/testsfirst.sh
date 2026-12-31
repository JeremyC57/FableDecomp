#!/bin/bash
# testsfirst.sh KIT: stops the build unless every row's test linked and passed on the draft objects (alltests.sh over FOLDER/all.lst; FOLDER from k/KIT/folder.txt, which mkkit.sh writes).
# A finished run counts only when it is newer than every draft, header and test of the folder and names every row with PASS.
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; K=${1:?}; F=$(cat $L/k/$K/folder.txt 2>/dev/null); D=$L/v12/$F
[ -n "$F" ] && [ -s $D/all.lst ] || { echo "TESTS_FIRST STOP $K: no k/$K/folder.txt or no all.lst"; exit 1; }
cmp -s <(sort $D/all.lst) <(sort $L/v12/$K.lst) || { echo "TESTS_FIRST STOP $K: $F/all.lst is not the kit's list, run mkkit.sh"; exit 1; }
good() { [ -s $D/alltests.out ] && [ -z "$(find $D/src $D/inc $D/test $D/flags $D/all.lst -type f -newer $D/alltests.out 2>/dev/null | head -1)" ] && cmp -s <(sort -u $D/all.lst) <(grep -E "^[0-9a-f]{8} PASS$" $D/alltests.out | cut -c1-8 | sort -u) && ! grep -qvE "^[0-9a-f]{8} PASS$" $D/alltests.out; }
good || { bash $L/v12/one03/t/alltests.sh $F $D/all.lst > $L/pm/tests_$F.out 2>&1; good || { echo "TESTS_FIRST STOP $K: not PASS on the draft objects:"; grep -vE "^[0-9a-f]{8} PASS$" $D/alltests.out | cut -c1-200 | head -40; exit 1; }; }
python3 $L/v12/one03/t/localkept.py $K $F || { echo "TESTS_FIRST STOP $K: a row defines a class that has a shared header and is not in the kit's LOCAL_KEPT.tsv, or the list names one that is not there"; exit 1; }   # per-kit list: main 2026-12-28, C_NR401_1
python3 $L/v12/one03/t/units.py $F || { echo "TESTS_FIRST STOP $K: rows of one unit include different files"; exit 1; }
python3 $L/v12/one03/t/altname.py $F || { echo "TESTS_FIRST STOP $K: a stand-in that the C library shadows"; exit 1; }
python3 $L/v12/one03/t/homes.py --kit $F $K || { echo "TESTS_FIRST STOP $K: a copy in a draft object differs from its home (homes known by a Leaf line only are read too)"; exit 1; }
echo "localmodel.py (a hit is read before the build):"; python3 $L/v12/one03/t/localmodel.py $S/wt_coord $(sed "s,.*,$D/src/&.cpp," $D/all.lst)
echo "TESTS_FIRST $K $(wc -l < $D/all.lst) rows, all PASS on the draft objects"
