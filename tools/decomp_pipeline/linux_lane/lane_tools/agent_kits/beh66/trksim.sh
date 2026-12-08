#!/bin/bash
# trksim.sh <run>...: shadow worktree with each run's rows/<a>.cpp over the landed source (+ the run's TABLE_CHANGES applied to a reloc_bindings copy
# and SELF_SYMBOLS lines replacing self_symbols), naming_status --dump-rec there, and the status moves against $A/trk/rec.json
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
SH=$A/shadow; args=(); for R in "$@"; do for a in $(cat $R/rows.txt); do f=$(cd $W && ls rebuild/src/compiled/*/*/*_$a.cpp | head -1); args+=("$f=$R/rows/$a.cpp"); done; done
python3 $A/tools/mkshadow.py $SH $W "${args[@]}" rebuild/oracles/self_symbols.tsv=$W/rebuild/oracles/self_symbols.tsv rebuild/oracles/reloc_bindings.tsv=$W/rebuild/oracles/reloc_bindings.tsv tools/decomp_pipeline/naming_status.py=$W/tools/decomp_pipeline/naming_status.py $EXTRA_REPS >/dev/null
for R in "$@"; do python3 - $SH/rebuild/oracles/self_symbols.tsv $R/SELF_SYMBOLS.tsv <<'PY'
import sys
p,s=sys.argv[1],sys.argv[2]; new={l.split('\t')[0]:l.split('\t')[:2] for l in open(s).read().splitlines()[1:]}
L=open(p).read().splitlines(); out=[]
for l in L:
    f=l.split('\t')
    if f[0] in new: f[1]=new[f[0]][1]; l='\t'.join(f); new[f[0]]=None
    out.append(l)
open(p,'w').write('\n'.join(out)+'\n')
PY
[ -s $R/TABLE_CHANGES.tsv ] && [ $(wc -l < $R/TABLE_CHANGES.tsv) -gt 1 ] && FABLE_ROOT=$SH python3 $(find $W/tools -name apply_table.py | head -1) $R/TABLE_CHANGES.tsv | tail -1; done
cd $SH && python3 tools/decomp_pipeline/naming_status.py --out $A/work/trk_sim --dump-rec $A/work/trk_sim.json >/dev/null 2>&1
python3 -c "
import json; a=json.load(open('$A/trk/rec.json')); b=json.load(open('$A/work/trk_sim.json'))
for k in sorted(set(a)|set(b)):
    x=a.get(k,{}).get('status'); y=b.get(k,{}).get('status')
    if x!=y: print(k,x,y)"
