"""openlist.py : objnames.tsv without the uses C (or A's other lanes) holds -> $L/openlist.tsv: target, class, right name (own / PDB / majority), wrong name, rows free or ED4's"""
import os,sys,subprocess,re,collections
L=os.environ['L']; W=os.environ['W']
C={}
for b in ('FullDecomp','FullDecomp-C'):
    t=subprocess.run(['git','show','origin/%s:rebuild/candidates/manual/COORDINATION_CLAIMS.tsv'%b],capture_output=True,cwd=W).stdout.decode('utf-8','replace')
    for i,l in enumerate(t.split('\n')):
        q=l.split('\t')
        if len(q)<5: continue
        for a in set(re.findall(r'\b[0-9a-f]{8}\b',q[2].lower())):
            k=(q[0],i); 
            if a not in C or C[a][0]<=k: C[a]=(k,q[1],q[4],(q[5] if len(q)>5 else '')[:60])
pdb=set(x.strip() for x in open(L+'/pdbn.txt',errors='replace'))
N=collections.defaultdict(list)
for l in open(L+'/objnames.tsv'):
    q=l.rstrip('\n').split('\t'); N[q[0]].append((q[1],int(q[2]),q[3],q[4].split()))
A=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x0',s)
o=open(L+'/openlist.tsv','w'); st=collections.Counter()
for t,x in sorted(N.items()):
    if len({A(y[0]) for y in x})<2: st['anon hash only']+=1; continue
    own=[y for y in x if y[2]=='own']; P=[y for y in x if y[0] in pdb]
    if own and own[0][0] in pdb: r,c=own[0][0],'own_pdb'
    elif len(P)==1: r,c=P[0][0],'one_pdb'
    elif len(P)>1: r,c='','multi_pdb'
    elif own: r,c=own[0][0],'own_only'
    else: r,c=max(x,key=lambda y:y[1])[0],'majority'
    for y in x:
        if y[0]==r: continue
        fr=[a for a in y[3] if not (a in C and C[a][1]=='C' and C[a][2]=='claimed')]; hc=len(y[3])-len(fr)
        st[c+(' free' if fr else ' C')]+=1
        if fr: o.write('\t'.join((t,c,r,y[0],y[2],str(hc),' '.join(fr)))+'\n')
print(st)
