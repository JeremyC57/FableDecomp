# tpatch.sh KIT : tests of r/KIT/tests/*_ROW_test.cpp against HEAD -> r/KIT/patches/ROW.test.patch
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; W=$S/wt_cb2_g; K=$1; R=$L/r/$K; mkdir -p $R/patches
for t in $R/tests/*_test.cpp; do a=$(basename $t _test.cpp | grep -o '[0-9a-f]\{8\}$'); f=$(git -C $W ls-files rebuild/tests | grep "_${a}_test.cpp$")
 [ -n "$f" ] || { echo "$a: no test at HEAD"; continue; }
 { echo "diff --git a/$f b/$f"; diff -u <(git -C $W show HEAD:$f) $t | sed "1s#.*#--- a/$f#;2s#.*#+++ b/$f#"; } > $R/patches/$a.test.patch; echo "$a $(grep -c '^[+-][^+-]' $R/patches/$a.test.patch) lines"; done
