# trk.sh: tracker before and after the kit's binding edits, on the trial tree nv/vtp/KIT/t (sources of the kit), as step 8 of land_check.sh compares them
S=SCRATCH; L=$S/lanes/CB3; K=C_NTEXT_1; W=$S/lanes/CB3/nx1; T=$L/nv/vtp/$K/t; H=$S/wt_cb3_t; mkdir -p $W/trk; source $S/wine/env.sh >/dev/null 2>&1
python3 - $H $T $L/in/$K/HAND.tsv <<'P'
import sys,os
H,T,F=sys.argv[1:]; p='/rebuild/oracles/reloc_bindings.tsv'; t=open(H+p).read().split('\n'); n=0
for l in open(F).read().split('\n')[1:]:
    if not l: continue
    o,a,b,x=l.split('\t'); k=[i for i,q in enumerate(t) if q.split('\t')[:3]==[a,x,o]]; print(o,x,'old lines',len(k),'new line there',any(q.split('\t')[:2]==[b,x] for q in t))
    for i in reversed(k): del t[i]
    if not any(q.split('\t')[:2]==[b,x] for q in t): t.append('\t'.join([b,x,o]))
os.path.islink(T+p) and os.remove(T+p); open(T+p,'w').write('\n'.join([q for q in t if q])+'\n')
p='/rebuild/oracles/descriptive_names.tsv'; DL=[l.split('\t') for l in open(F.replace('HAND','DESCRIPTIVE')).read().split('\n')[1:] if l]; gone={tuple(q[1:3]) for q in DL if q[0]=='delete'}; t='\n'.join(l for l in open(H+p).read().rstrip('\n').split('\n') if tuple(l.split('\t')[:2]) not in gone)+'\n'+''.join('\t'.join(q[1:])+'\n' for q in DL if q[0]=='add'); os.path.islink(T+p) and os.remove(T+p); open(T+p,'w').write(t)
p='/rebuild/manifest/functions.tsv'; R={q[0]:q[1:3] for q in (l.split('\t') for l in open(F.replace('HAND','MANIFEST_RELABEL')).read().split('\n')[1:] if l)}; o=[]
for l in open(H+p,newline='').read().split('\n'):
    q=l.split('\t')
    if q[0] in R: q[1],q[2]=R[q[0]][1],R[q[0]][0]
    o.append('\t'.join(q))
os.path.islink(T+p) and os.remove(T+p); open(T+p,'w',newline='').write('\n'.join(o))
p='/rebuild/oracles/auto-re-candidates.tsv'; R={q[0]:q[1] for q in (l.split('\t') for l in open(F.replace('HAND','LABELS')).read().split('\n')[1:] if l)}; o=[]
for l in open(H+p,newline='',encoding='latin1').read().split('\n'):
    q=l.split('\t')
    if q[0] in R: q[1]=R[q[0]]
    o.append('\t'.join(q))
os.path.islink(T+p) and os.remove(T+p); open(T+p,'w',newline='',encoding='latin1').write('\n'.join(o))
P
for x in $H/rebuild/*; do [ -e $T/rebuild/$(basename $x) ] || ln -s $x $T/rebuild/; done
python3 -B $H/tools/decomp_pipeline/naming_status.py --out $W/trk/o0 --dump-rec $W/trk/base.json > $W/trk/0.log 2>&1; echo rc $?
python3 -B $T/tools/decomp_pipeline/naming_status.py --out $W/trk/o1 --dump-rec $W/trk/after.json > $W/trk/1.log 2>&1; echo rc $?
python3 - $W/trk <<'P'
import json,sys
b,a=(json.load(open(sys.argv[1]+'/'+f)) for f in('base.json','after.json')); st=lambda r:(r or {}).get('status','-')
for x in sorted(set(a)|set(b)):
    if st(a.get(x))!=st(b.get(x)): print('\t'.join((x,st(b.get(x)),st(a.get(x)))))
    elif (a[x].get('n_spellings') or 0)>(b[x].get('n_spellings') or 0): print('GAIN',x)
P
rm -rf $W/trk/o0 $W/trk/o1 $W/trk/*.json
