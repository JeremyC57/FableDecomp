#!/bin/bash
# pkscreen.sh ADDR [NEWSELF]: pk_all on the probe's port object; prints NEQ/NEQ_AMBIG lines whose symbol the HEAD object did not define
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; cd $S/wt_p4b7; source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$S/wt_p4b7
a=$1; L=${2:-$(grep -P "^$a" $S/p4b/r7/R7_VARIANTS.tsv | cut -f3)}
python3 -I -B tools/decomp_pipeline/linux_lane/lane_tools/pk_all/pk_all.py $S/p4b/stl3/obj/$a.head.obj $a --tsv --nohome=rebuild/oracles/nohome_copies.tsv 2>/dev/null | awk -F'\t' '$1!~/^#/{print $1"\t"$NF}' > $S/p4b/stl3/obj/$a.headpk
python3 -I -B tools/decomp_pipeline/linux_lane/lane_tools/pk_all/pk_all.py $S/p4b/stl3/obj/$a.port.obj $a "--leaf=$L" --tsv --nohome=rebuild/oracles/nohome_copies.tsv --reach-vtables 2>/dev/null > $S/p4b/stl3/obj/$a.portpk
python3 - $S/p4b/stl3/obj/$a.headpk $S/p4b/stl3/obj/$a.portpk <<'PY'
import sys
h={l.rstrip('\n').split('\t')[-1]:l.split('\t')[0] for l in open(sys.argv[1])}
bad=[l.rstrip('\n').split('\t') for l in open(sys.argv[2]) if l.startswith('NEQ')]
g=[(q[0],q[2],q[7],q[8],q[-1][:100]) for q in bad if h.get(q[-1])!=q[0]]
print('gainedNEQ',len(g)); [print('  ',x) for x in g]
PY
