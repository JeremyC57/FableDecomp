#!/usr/bin/env bash
# pk_census.sh <objdir> <addrs.txt> <outdir> <copy-regex>: pk_all --leaf=<row Leaf, else the self_symbols self> on each census object;
# prints the leaf used and the lines whose symbol matches <copy-regex>.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF519
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; mkdir -p $3
for a in $(cat $2); do
  s=$(grep -A2 "Address = '$a'" rebuild/build_candidates.ps1 | grep "Source =" | sed "s/.*'\(.*\)'/\1/")
  l=$(grep -m1 '^// Leaf:' rebuild/src/compiled/$s | sed 's#^// Leaf: *##; s/ .*//'); src=leaf
  case "$l" in \?*@@*) ;; *) l=$(awk -F'\t' -v a=$a '$1==a{x=$2} END{print x}' rebuild/oracles/self_symbols.tsv); src=self_symbols;; esac
  timeout 900 python3 -I -B $A/tools/pk_all.py $1/$a.obj $a --leaf="$l" --tsv > $3/pk_$a.tsv 2>&1
  echo "## $a ($src) $(grep '^# leaf' $3/pk_$a.tsv | cut -c1-90)"
  grep -v '^#' $3/pk_$a.tsv | awk -F'\t' -v r="$4" '$NF ~ r' | cut -f1-9 | tr '\n' ' '; echo
done
