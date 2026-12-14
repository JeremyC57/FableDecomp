#!/bin/bash
# restage.sh <codex33 extract> <replayed pass 33 include tree> <out dir> : rebuild the four staged change sets of held5/ from the Codex pass 33
# extract (data only: files are copied and edited as text, nothing from the package is run). units/<unit>/FILES.tsv lists the expected sha1 of
# every staged file. CATALOG.tsv / TABLE_EDITS.tsv / MANIFEST.tsv per unit are in held5/units/. ORACLE lines are cut from the retail exe at landing.
set -e; X=$1; INC=$2; H=$3; ST=$X/owner-checks/units-nav63/stage/rebuild; T=$(cd "$(dirname "$0")" && pwd)
for u in headunit63 deedunit63 allocatorunit63 eventunit63; do mkdir -p $H/$u/rebuild/src/compiled/00 $H/$u/rebuild/tests/00; done
# headunit63: Codex's staged pair, one owner comment line added
cp -r $ST/src/compiled/00/75 $H/headunit63/rebuild/src/compiled/00/; cp -r $ST/tests/00/75 $H/headunit63/rebuild/tests/00/
# deedunit63: Codex's staged pair + the two companion respells (0x007BB660, 0x00700780) from rows/007bb1f0/respell
cp -r $ST/src/compiled/00/7b $H/deedunit63/rebuild/src/compiled/00/; cp -r $ST/tests/00/7b $H/deedunit63/rebuild/tests/00/
R=$X/rows/007bb1f0/respell; mkdir -p $H/deedunit63/rebuild/src/compiled/00/70 $H/deedunit63/rebuild/tests/00/70
cp $R/007bb660/007bb660.cpp $H/deedunit63/rebuild/src/compiled/00/7b/CThingSearchTools_GetAllThings_007bb660.cpp
cp $R/007bb660/007bb660_test.cpp $H/deedunit63/rebuild/tests/00/7b/CThingSearchTools_GetAllThings_007bb660_test.cpp
cp $R/00700780/00700780.cpp $H/deedunit63/rebuild/src/compiled/00/70/COpinionReactionManager_AttachOpinionSource_00700780.cpp
cp $R/00700780/00700780_test.cpp $H/deedunit63/rebuild/tests/00/70/COpinionReactionManager_AttachOpinionSource_00700780_test.cpp
# allocatorunit63: Codex's six files with RotateLeft <-> RotateRight swapped in every file and in the two file names (NAME_FIXES.tsv)
A=$H/allocatorunit63/rebuild; mkdir -p $A/src/compiled/00/a6 $A/tests/00/a6
for f in $ST/src/compiled/00/a6/* $ST/tests/00/a6/*; do rel=${f#$ST/}; b=$(basename $rel); d=$(dirname $rel); nb=$b
  case $b in *RotateRight_00a64680*) nb=${b/RotateRight/RotateLeft};; *RotateLeft_00a646e0*) nb=${b/RotateLeft/RotateRight};; esac
  sed -e 's/RotateLeft/@@RL@@/g' -e 's/RotateRight/RotateLeft/g' -e 's/@@RL@@/RotateRight/g' $f > $A/$d/$nb; done
printf 'rebuild/src/compiled/00/a6/CMemoryAllocatorVariableSize_RotateLeft_00a646e0.cpp\nrebuild/tests/00/a6/CMemoryAllocatorVariableSize_RotateLeft_00a646e0_test.cpp\n' > $H/allocatorunit63/REMOVE.txt
# eventunit63: Codex's 26 + 26 files unchanged, and its AFTER_MERGE.json applied to copies of three libpk headers
cp -r $ST/src/compiled/00/c2 $H/eventunit63/rebuild/src/compiled/00/; cp -r $ST/tests/00/c2 $H/eventunit63/rebuild/tests/00/
python3 -I $T/restage_edits.py $X $INC $H
