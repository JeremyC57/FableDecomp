"""holders.py : holder of every address (last claim line of COORDINATION_CLAIMS.tsv on FullDecomp and FullDecomp-C, else C's ROWS.tsv) -> $L/holders.pkl"""
import subprocess,re,pickle,os
E='rebuild/candidates/manual/naming/link_first/name_risk/research/editors/'; H={}; M={}
for b in ('FullDecomp-C','FullDecomp'):
    t=subprocess.run(['git','show','origin/%s:rebuild/candidates/manual/COORDINATION_CLAIMS.tsv'%b],capture_output=True).stdout.decode('utf-8','replace')
    for i,l in enumerate(t.split('\n')):
        q=l.split('\t')
        if len(q)<5: continue
        for a in set(x.lower() for x in re.findall(r'\b(?:0x)?([0-9a-fA-F]{8})\b',q[2])):
            k=(q[0],i)
            if a not in M or k[0]>=M[a][0]: M[a]=k; H[a]=q[1] if q[4]=='claimed' else None
P=set()
t=subprocess.run(['git','show','origin/FullDecomp-C:'+E+'ROWS.tsv'],capture_output=True).stdout.decode('utf-8','replace')
for l in t.split('\n'):
    a=l.split('\t')[0].lower().replace('0x','')
    if re.fullmatch('[0-9a-f]{8}',a): P.add(a)
C={a:h for a,h in H.items() if h}
for a in P:
    if H.get(a) is None and a not in H: C[a]='C-plan'
    elif H.get(a) is None: C.setdefault(a,'C-plan')
pickle.dump(C,open(os.environ['L']+'/holders.pkl','wb')); import collections; print(collections.Counter(C.values()))
