#!/bin/bash
# mkpatch.sh KIT LST HEADERS...: the texts of ui/src, ui/test and ui/inc of the kit's rows and headers -> k/KIT.patch (through the clean tree W, which is clean again afterwards)
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=$1; LST=$2; shift 2; D=${UID_DIR:-$L/v12/ui}; cd $W; [ -z "$(git status --porcelain)" ] || { echo "W not clean"; exit 1; }
put() { if grep -q $'\r' <(git show HEAD:$2); then sed 's/\r$//; s/$/\r/' $1 > $2; else sed 's/\r$//' $1 > $2; fi; }
for a in $(cat $LST); do put $D/src/$a.cpp $(git ls-files "rebuild/src/compiled/*$a.cpp"); [ -f $D/test/$a.cpp ] && put $D/test/$a.cpp $(git ls-files "rebuild/tests/*${a}_test.cpp"); done
for h in "$@"; do put $D/inc/engine/$h rebuild/include/engine/$h; done
if [ -f $D/inc/fable_ime.h ]; then put $D/inc/fable_ime.h rebuild/include/fable_ime.h; fi
git diff --stat | tail -40; git diff > $L/k/$N.patch; git checkout -q -- .; git status --porcelain | head -3
