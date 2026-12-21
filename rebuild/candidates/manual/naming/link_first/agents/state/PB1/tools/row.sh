#!/bin/bash
# row.sh ADDR [N] : HEAD row path + header comments + retail disasm of N bytes (size from EVIDENCE)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/p9_pb1.env >/dev/null 2>&1; a=$1
f=$(ls $S/wt_mc1/rebuild/src/compiled/*/*/*_$a.cpp 2>/dev/null | head -1); echo "## $f"; cat $f
n=${2:-$(awk -F'\t' -v a=$a '$1==a{print $6}' $S/research/pilot/EVIDENCE_ALL.tsv)}
python3 $S/p9_pb1/tools/xdis.py $a ${n:-64}
