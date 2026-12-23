#!/bin/bash
# hwsync.sh COMMIT KDIR.. : trial tree hw = COMMIT's rebuild/ and tools/ + the header patches and drafts of the kits not landed yet
B=LANEROOT/p9_b7; source $B/env2; cd $B; N=$1; shift
git -C $W archive $N rebuild tools ':(exclude)rebuild/candidates/manual' | tar x -C hw || exit 1
for k in "$@"; do for h in $(grep -B1 -A1 '^+++ b/' $k/headers.patch 2>/dev/null | grep -B2 '^@@ -0,0' | sed -n 's|^+++ b/\([^[:space:]]*\).*|\1|p'); do git -C $W cat-file -e $N:$h 2>/dev/null || rm -f hw/$h; done; done   # headers a kit creates
for k in "$@"; do [ -s $k/headers.patch ] && { (cd hw && patch -p1 -s --no-backup-if-mismatch -i $B/$k/headers.patch) > SCRATCH/hp.txt 2>&1 || { echo "PATCH $k"; head -3 SCRATCH/hp.txt; }; }
for p in $k/p/*.cpp; do b=$(basename $p .cpp); a=${b:0:8}; case "$k/$a" in kc2/008e57d0|kc2/008e60d0|kc2/006689e0|kc2/006fe5b0|kc2/00877eb0|kc2/00877f40|kc2/0048d0d0|kc2/0048d5c0|kc2/004adcb0) continue;; esac; case $b in *_test) g=$(ls hw/rebuild/tests/*/*/*_${a}_test.cpp 2>/dev/null | head -1);; *) g=$(ls hw/rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp 2>/dev/null | head -1);; esac; [ -n "$g" ] && cp $p "$g" || echo "no file $k $b"; done; done
echo $N > hw.commit; echo HWSYNC_DONE
