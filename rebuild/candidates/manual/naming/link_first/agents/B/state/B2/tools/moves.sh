#!/bin/bash
# moves.sh KITOUT : tracker of the worktree (edits in place) with the kit's TABLE_CHANGES + SELF_SYMBOLS applied, vs the clean-HEAD
# baseline (made here from a patch round trip). Prints moves.
source "${B_ENV:?set B_ENV to the producer env file}"; K=$1; cd $W || exit 1
O=$S/p9_b2/_mv; rm -rf $O; mkdir -p $O
git -C $W diff > $O/edits.patch
git -C $W checkout -q -- rebuild
python3 tools/decomp_pipeline/naming_status.py --out $O/head >/dev/null 2>&1
git -C $W apply $O/edits.patch || { echo PATCH_REAPPLY_FAILED; exit 2; }
FABLE_ROOT=$W python3 $LT/naming_batch/apply_table.py $K/TABLE_CHANGES.tsv > $O/apply.log 2>&1; grep -i 'miss\|multi\|before' $O/apply.log | head -5
python3 - $K <<'PY'
import sys,os
K=sys.argv[1]; W=os.environ['W']
for f,col in (('SELF_SYMBOLS.tsv','self_symbols.tsv'),):
    if not os.path.exists(K+'/'+f): continue
    new={l.split('\t')[0]:l for l in open(K+'/'+f).read().splitlines() if l.strip() and not l.startswith('address')}
    if not new: continue
    ss=os.path.join(W,'rebuild/oracles/'+col); L=open(ss).read().rstrip('\n').split('\n'); out=[]; seen=set()
    for l in L:
        a=l.split('\t')[0]
        if a in new: out.append(new[a]); seen.add(a)
        else: out.append(l)
    out+= [l for a,l in new.items() if a not in seen]
    open(ss,'w').write('\n'.join(out)+'\n')
PY
python3 tools/decomp_pipeline/naming_status.py --out $O/kit >/dev/null 2>&1
git -C $W checkout -q -- rebuild/oracles
python3 - $O <<'PY'
import sys
O=sys.argv[1]
def rd(p): return {l.split('\t')[0]:l.split('\t')[3] for l in open(p).read().splitlines()[1:]}
h=rd(O+'/head/NAMES.tsv'); k=rd(O+'/kit/NAMES.tsv')
print('address\tfrom\tto')
for x in sorted(set(k)|set(h)):
    if h.get(x)!=k.get(x): print(f'{x}\t{h.get(x)}\t{k.get(x)}')
PY
