#!/bin/bash
# viewtrial.sh FOLDERNAME: viewcheck.py on the trial sources before the build
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; f=${1:?}; D=$L/pm/view/$f; rm -rf "${L:?}/pm/view/${f:?}"; mkdir -p $D/stage/rebuild/include; H=$(ls -d $L/v12/kt/head_*)
cp -r $L/v12/$f/inc/. $D/stage/rebuild/include/; for a in $(cat $L/v12/$f/all.lst); do r=$(ls $H/rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp); r=${r#$H/}; mkdir -p $D/stage/$(dirname $r); cp $L/v12/$f/src/$a.cpp $D/stage/$r; done; cp $L/v12/$f/all.lst $D/rows.txt
python3 $S/research/viewcheck.py $D | tail -n ${2:-6} | cut -c1-260
