"""bcmp.py: every slot name of retail's tables against the names account B has settled (FINISHED, PLAN1-4); prints contradictions"""
import re,glob,os,clp,ren
S=os.environ['S']; B={}
for f in glob.glob(S+'/research/B_plans/*.tsv'):
    if 'HOT' in f: continue
    for l in open(f,errors='replace'):
        c=l.rstrip('\n').split('\t'); a=[x.lower().replace('0x','').zfill(8) for x in c if re.fullmatch(r'(0x)?(00)?[0-9a-fA-F]{6}',x)]
        n=[x for x in c if x.startswith('?')]
        if a and n: B.setdefault(a[0],{}).setdefault(os.path.basename(f),n)
W={}
for t,x in clp.TR.items():
    for a,l,p,s in x['slots']:
        if p: W.setdefault(a,p)
k=bad=0
for a in B:
    if a in W:
        k+=1; al=[clp.E(n) for v in B[a].values() for n in v]
        if clp.E(W[a]) not in al: bad+=1; print(a,W[a],{f:v[-1] for f,v in B[a].items()})
print('addresses in both',k,'contradictions',bad)
a=next(x for x in B if x in W); W[a]='?Wrong@CWrong@@QAEXXZ'; print('deliberate mistake', 'FOUND' if clp.E(W[a]) not in [clp.E(n) for v in B[a].values() for n in v] else 'MISSED')
