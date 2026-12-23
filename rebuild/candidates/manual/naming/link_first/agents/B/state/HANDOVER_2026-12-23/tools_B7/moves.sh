#!/bin/bash
# moves.sh KITOUT : tracker of the worktree (edits in place) with the kit's TABLE_CHANGES + SELF_SYMBOLS applied, vs the clean-HEAD
# baseline (made here from a patch round trip). Prints moves.
source LANEROOT/p9_b7/env2; K=$1; cd $W || exit 1
O=$S/p9_b7/_mv; rm -rf $O; mkdir -p $O
git -C $W diff > $O/edits.patch
git -C $W checkout -q -- rebuild
python3 tools/decomp_pipeline/naming_status.py --out $O/head >/dev/null 2>&1
git -C $W apply $O/edits.patch || { echo PATCH_REAPPLY_FAILED; exit 2; }
cp $W/rebuild/build_candidates.ps1 $O/ps1.keep; cp $W/rebuild/manifest/functions.tsv $O/man.keep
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
p=K+'/DESCRIPTIVE.tsv'   # add lines of the kit, as the landing does (the tracker counts such a name as agree_descriptive)
if os.path.exists(p):
    ds=os.path.join(W,'rebuild/oracles/descriptive_names.tsv'); L=open(ds).read().rstrip('\n').split('\n'); A=[l.split('\t') for l in open(p).read().splitlines()[1:] if l.strip()]
    DR={q[1] for q in A if q[0]!='add'}; L=[l for l in L if l.split('\t')[0] not in DR]+['\t'.join(q[1:]) for q in A if q[0]!='delete']; open(ds,'w').write('\n'.join(L)+'\n')
# Module (catalog) and module/name (manifest) edits of the kit, as the landing does (2026-12-22: before that 0059271d and 004378b0 came out as catalog_standin)
import re
q=K+'/CATALOG_EDITS.tsv'; c=W+'/rebuild/build_candidates.ps1'
if os.path.exists(q):
    t=open(c,encoding='utf-8-sig',newline='').read()
    for l in open(q).read().splitlines()[1:]:
        f=l.split('\t')
        if len(f)>3 and f[1]=='Module':
            t,n=re.subn(r"(Address = '%s'\s+Module = ')[^']*'"%f[0],lambda m:m[1]+f[3]+"'",t); assert n==1,f
    open(c,'w',encoding='utf-8-sig',newline='').write(t)
q=K+'/MANIFEST_RELABEL.tsv'; c=W+'/rebuild/manifest/functions.tsv'
if os.path.exists(q):
    R={l.split('\t')[0]:l.split('\t')[1:3] for l in open(q).read().splitlines()[1:]}; L=open(c,encoding='utf-8',newline='').read().split('\n')
    for i,l in enumerate(L):
        f=l.split('\t')
        if f[0] in R: f[1:3]=R[f[0]][::-1]; L[i]='\t'.join(f)
    open(c,'w',encoding='utf-8',newline='').write('\n'.join(L))
    c=W+'/rebuild/oracles/auto-re-candidates.tsv'; L=open(c,encoding='utf-8',newline='').read().split('\n')   # the tracker reads the catalog name here
    for i,l in enumerate(L):
        f=l.split('\t')
        if f[0].lower() in R and len(f)>1: m,n=R[f[0].lower()]; f[1]=m+'::'+n if m else n; L[i]='\t'.join(f)
    open(c,'w',encoding='utf-8',newline='').write('\n'.join(L))
PY
python3 tools/decomp_pipeline/naming_status.py --out $O/kit >/dev/null 2>&1
cp $O/ps1.keep $W/rebuild/build_candidates.ps1; cp $O/man.keep $W/rebuild/manifest/functions.tsv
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
