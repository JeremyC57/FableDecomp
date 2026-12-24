#!/bin/bash
# prepne4.sh NAME: apply k/C_NAME.patch (made from patch0) to blt and make the kit files from ne4/NAME; then compare functions, copies and tests
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; B=${1:?}; export N=C_$B I=$L/ne4/$B; K=$L/k/$N; Q=$L/v12/$B; mkdir -p $K $Q $L/out/$N
if [ ! -d $Q/orig ]; then
sed "/^+/s/NE3_/C_/g" $K.patch0 > $K.patch; cd $L/blt; for f in $(grep "^diff --git" $K.patch | sed 's/.* b\///'); do [ -f $f ] && { mkdir -p $Q/orig/$(dirname $f); cp $f $Q/orig/$f; }; done; git apply --whitespace=nowarn $K.patch || { rm -rf "${Q:?}/orig"; exit 1; }; fi
python3 - <<'E'
import os,re
L=os.environ['L']; N=os.environ['N']; I=os.environ['I']+'/'; r=lambda f:[l.split('\t') for l in open(I+f,encoding='utf-8').read().splitlines()]
leaf=dict((q[0],q[1]) for q in r('leaf.tsv')); lab={q[0]:q[2] for q in r('LABELS.tsv')[1:]}; o=[]
for q in r('MANIFEST_RELABEL.tsv')[1:]: o.append('\t'.join((q[0],q[1],q[2],lab[q[0]]+'; the compiled name of the row is '+leaf[q[0]])))
for q in r('CATALOG_EDITS.tsv')[1:]:
    if q[1] in('CompilerFlags','PassPattern'): o.append('\t'.join((q[0],{'CompilerFlags':'=flags','PassPattern':'=pattern'}[q[1]],q[2],q[3])))
open(L+'/k/%s.spec.tsv'%N,'w').write('\n'.join(sorted(o))+'\n')
k=[f for f in os.listdir(I) if f.startswith('NE3_') and f.endswith('.tsv')][0]; t=r(k)
open(L+'/k/%s/KIT.tsv'%N,'w').write('\n'.join('\t'.join(q if i==0 else [q[0],N,'respell']+q[3:]) for i,q in enumerate(t))+'\n')
d={}
for l in open(os.environ['W']+'/rebuild/oracles/descriptive_names.tsv',errors='replace'): q=l.split('\t'); d[q[0]]=q[1]
for f in ('HAND.tsv','DESCRIPTIVE.tsv'):
    if os.path.exists(I+f): open(L+'/k/%s/%s'%(N,f),'w').write(open(I+f).read())
for l in open(L+'/k/%s/DESCRIPTIVE.tsv'%N).read().splitlines()[1:]:
    q=l.split('\t'); w=d.get(q[1])
    if (q[0]=='add')!=(w is None): print('ACTION',q[:3],w)
print('names',len(lab),'relabel',len(o),'own',len(leaf),'kit',len(t)-1,[l for l in open(I+'HAND.tsv') if '$T' in l.split('\t')[1][:3] or 'CxxFrame' in l][:5])
E
grep -oE "[0-9a-f]{8}" $I/rows_own.txt > $Q/own.lst; cp $L/k/claims_lane/$B.rows $Q/all.lst; cd $L/blt; export W=$L/blt FABLE_ROOT=$L/blt FABLE_REPO=$L/blt PYTHONPATH=$L/t; python3 $L/t/setflags.py $K.spec.tsv 2>&1 | grep -v " -> " | tail -2; python3 $L/t/author.py $L/out/$N $K.spec.tsv >/dev/null 2>&1
EQJ=1 python3 $L/t/eqall2.py $(cat $Q/own.lst) | cut -c1-300; echo usedcopies:; python3 $L/t/usedcopies.py $L/v12/cx $Q/own.lst | cut -c1-250; python3 $S/r2/names/mk.py chk $(sed "s#.*#$L/v12/cx/&.obj#" $Q/own.lst) 2>&1 | cut -f2- | sort | uniq -c | cut -c1-200 | head; python3 $L/t/dircheck.py $N; bash $L/t/sigcheck.sh $N | tail -2; bash $L/t/xttp.sh $L/blt $K.patch $N $(cat $Q/all.lst) > $Q/tests.log 2>&1; grep -v PASS $Q/tests.log | head; tail -1 $Q/tests.log; echo PREP END
