#!/bin/bash
# refs.sh ADDR : unresolved symbols whose target is ADDR and the rows that reference each (link probe coff.tsv U lines)
source /tmp/claude-0/s/998039617953/scratchpad/p9_cx1/env.sh
a=$1; awk -F'\t' -v a=$a '$6 ~ a{print $2}' $LP/coffonly/unresolved.tsv | while IFS= read -r s; do echo "$s"; awk -F'\t' -v s="$s" '$3==s && $2=="U"{printf "   %s", $1}' $LP/coff.tsv; echo; done
