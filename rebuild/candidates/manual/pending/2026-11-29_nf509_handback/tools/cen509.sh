#!/usr/bin/env bash
# cen509.sh <tag> <list>: cen507 compile of a census list (chunk 150, cache) with the tree hash and a changed-after-stamp check (census508's tail).
: ${S:?}; W=$S/w22/agentNF509; R=/home/user/FableDecomp; t=$1; L=$2; cd $W; export PYTHONDONTWRITEBYTECODE=1
O=work/cen509_$t; mkdir -p $O; touch $O/stamp
( cd $R && find rebuild/include -type f | sort | xargs sha1sum | sha1sum | sed 's/ .*/  rebuild\/include (all files)/'; sha1sum rebuild/build_candidates.ps1 ) > $O/tree_hash.txt
timeout 900 python3 -u tools/cen507.py c509$t $L --chunk 150 > $O/compile.log 2>&1
echo "changed_after_stamp $(find $R/rebuild/include $R/rebuild/src/compiled $R/rebuild/build_candidates.ps1 -newer $O/stamp -type f | wc -l)" > $O/check.txt
echo done > $O/done
