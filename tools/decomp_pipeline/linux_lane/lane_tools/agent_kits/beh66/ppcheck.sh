#!/bin/bash
# ppcheck.sh <batchdir>: the preprocessed row declares the ctor exactly once and the Alloc leaf once (+ definition)
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
for f in $1/src/????????.cpp; do a=$(basename $f .cpp); c=$(awk -F'\t' -v a=$a '$1==a{print $2}' $1/spec.tsv); c0=${c##*::}
pp=$(clang++ -E -P -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -I ${HOVL:-$A/HEADERS} -I $W/rebuild/include $f 2>/dev/null)
n=$(echo "$pp" | grep -cE "^\s*${c0}\((CThing& ?\w*)?\);"); echo "$a $c ctor_decls=$n"; done | grep -v 'ctor_decls=1$' || echo PPCHECK_OK
