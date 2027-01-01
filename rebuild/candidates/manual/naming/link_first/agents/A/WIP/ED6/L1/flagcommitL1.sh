#!/bin/bash
# flagcommit.sh : dangling local commit on the real head ($1, default origin/FullDecomp) that holds ONLY the CompilerFlags lines of kit_C_ONE_LEFT1/CATALOG_EDITS.tsv in rebuild/build_candidates.ps1
# (coordinator, 31 Dec: the one exception to "never commit"; no ref, no push). Prints BASE=<commit> DROP=<real head>. After C's flagcommit.sh.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED2.env; cd $W; O=$(git rev-parse ${1:-origin/FullDecomp}); D=$(mktemp -d $L/nc/fc.XXXX); mkdir -p $D/rebuild
git show $O:rebuild/build_candidates.ps1 > $D/rebuild/build_candidates.ps1; awk -F'\t' 'NR>1&&$2=="CompilerFlags"{print $1"\t=flags\t"$3"\t"$4}' $L/kit_C_ONE_LEFT1/extra/CATALOG_EDITS.tsv > $D/spec.tsv
( cd $D; W=$D python3 $L/nc/setflags.py $D/spec.tsv ) >&2 || exit 1
export GIT_INDEX_FILE=$D/idx; git read-tree $O; h=$(git hash-object -w $D/rebuild/build_candidates.ps1); m=$(git ls-files -s rebuild/build_candidates.ps1 | cut -d' ' -f1); git update-index --cacheinfo $m,$h,rebuild/build_candidates.ps1; t=$(git write-tree); unset GIT_INDEX_FILE
c=$(printf 'tools: compiler flags for the build of C_ONE_LEFT1 (local, never pushed)\n' | git commit-tree $t -p $O); git diff $O $c >&2; rm -r "$D"; echo "BASE=$c DROP=$O"
