#!/bin/bash
# dmoves.sh KDIR : tracker with kDIR/out TABLE_CHANGES + SELF_SYMBOLS + kDIR/DESCRIPTIVE.tsv applied to the worktree oracles (restored after); prints statuses of KIT addresses + extra args
source /opt/fable_lane/p9_b4.env; KD=$1; shift; K=$KD/out; cd $W; O=$S/p9_b4/_mv2; rm -rf $O; mkdir -p $O
FABLE_ROOT=$W python3 $LT/naming_batch/apply_table.py $K/TABLE_CHANGES.tsv > $O/apply.log 2>&1
python3 - $K $KD <<'PY'
import sys,os
K,KD=sys.argv[1],sys.argv[2]; W=os.environ['W']
new={l.split('\t')[0]:l for l in open(K+'/SELF_SYMBOLS.tsv').read().splitlines() if l.strip() and not l.startswith('address')}
ss=os.path.join(W,'rebuild/oracles/self_symbols.tsv'); L=open(ss).read().rstrip('\n').split('\n')
open(ss,'w').write('\n'.join(new.get(l.split('\t')[0],l) for l in L)+'\n')
if os.path.exists(KD+'/DESCRIPTIVE.tsv'):
    d=os.path.join(W,'rebuild/oracles/descriptive_names.tsv')
    add=['\t'.join(l.split('\t')[1:]) for l in open(KD+'/DESCRIPTIVE.tsv').read().splitlines()[1:]]
    open(d,'a').write('\n'.join(add)+'\n')
PY
python3 tools/decomp_pipeline/naming_status.py --out $O/kit >/dev/null 2>&1
git checkout -q -- rebuild/oracles
A=$( (cut -f1 $KD/KIT.tsv | tail -n +2; cut -f4 $KD/HAND.tsv 2>/dev/null | tail -n +2; cut -f1 $KD/HAND.tsv 2>/dev/null | tail -n +2; echo "$@" | tr ' ' '\n') | sort -u | grep . | paste -sd'|')
grep -P "^($A)\t" $O/kit/NAMES.tsv | cut -f1,4
