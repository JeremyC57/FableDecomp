#!/bin/bash
# vtsim.sh "<run> ..." <obj>...: vtgate2 with W = a shadow of the worktree where each listed run's rows/<a>.cpp (HEAD path) and SELF_SYMBOLS.tsv are
# applied (i.e. the earlier runs landed), so slot spellings bound by a not-yet-landed respell run are seen as landed.
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
RUNS=$1; shift; SH=$A/shadow_vtn; args=()
for R in $RUNS; do for a in $(cat $R/rows.txt); do f=$(cd $W && ls rebuild/src/compiled/*/*/*_$a.cpp 2>/dev/null | head -1); [ -n "$f" ] && args+=("$f=$R/rows/$a.cpp"); done; done
python3 $A/tools/mkshadow.py $SH $W "${args[@]}" rebuild/oracles/self_symbols.tsv=$W/rebuild/oracles/self_symbols.tsv >/dev/null
for R in $RUNS; do python3 - $SH/rebuild/oracles/self_symbols.tsv $R/SELF_SYMBOLS.tsv <<'PY'
import sys
p,q=sys.argv[1:3]; new={l.split('\t')[0]:l.split('\t') for l in open(q).read().splitlines()[1:]}
out=[]
for l in open(p).read().splitlines():
    f=l.split('\t')
    if f[0] in new and new[f[0]]: f=new[f[0]]; new[f[0]]=None
    out.append('\t'.join(f))
out+=['\t'.join(v) for v in new.values() if v]; open(p,'w').write('\n'.join(out)+'\n')
PY
done
W=$SH python3 $S/w23/tools/vtnortti.py "$@"; rm -rf $SH
