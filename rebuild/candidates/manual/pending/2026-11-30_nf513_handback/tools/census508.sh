#!/usr/bin/env bash
# census508.sh <tag> <class...>: NF508 sound grouped census on one stamped tree: catalog copy refresh, tpcensus506 + gcen508 per class,
# union of the sound lists (naming rows + every class-present closure row + one ABSENT representative), cen507 compile (chunk 150, cache),
# then NOT_COMPILED and changed-after-stamp checks. Heavy; launch with nohup. Read with cen507 --read / refs507 / refsx507 on
# work/cen508_<tag>/list.txt afterwards.
: ${S:?}; W=$S/w22/agentNF513; R=/home/user/FableDecomp; t=$1; shift; cd $W; export PYTHONDONTWRITEBYTECODE=1
O=work/cen508_$t; mkdir -p $O; touch $O/stamp; bash tools/setup489.sh > $O/setup.log 2>&1
: > $O/list.txt
for c in "$@"; do python3 tools/tpcensus506.py $c work/sets/${c}_$t.txt > /dev/null; python3 tools/gcen508.py $c work/sets/${c}_$t.txt work/g_${c}_$t > $O/g_$c.log 2>&1; cat work/g_${c}_$t/compile_sound.txt >> $O/list.txt; done
sort -u -o $O/list.txt $O/list.txt
( cd $R && find rebuild/include -type f | sort | xargs sha1sum | sha1sum | sed 's/ .*/  rebuild\/include (all files)/'; sha1sum rebuild/build_candidates.ps1 ) > $O/tree_hash.txt
timeout 900 python3 -u tools/cen507.py c508$t $O/list.txt --chunk 150 > $O/compile.log 2>&1
printf '?\n' > $O/nopat.txt; python3 tools/cen507.py c508${t}chk $O/list.txt --read $O/nopat.txt 2>/dev/null | head -1 > $O/check.txt
echo "changed_after_stamp $(find $R/rebuild/include $R/rebuild/src/compiled $R/rebuild/build_candidates.ps1 -newer $O/stamp -type f | wc -l)" >> $O/check.txt
echo done > $O/done
