"""usersall.py KIT QLOG...: new own names from q logs; landed users outside the kit that call a row by another name than its new one"""
import sys,os,re,pickle,glob
L=os.environ['L']; K=sys.argv[1]; P=pickle.load(open(sorted(glob.glob(L+'/r/pairs_*.pkl'),key=os.path.getmtime)[-1],'rb'))[0]; R=set(open(f'{L}/in/{K}/rows.txt').read().split()); own={}
for f in sys.argv[2:]:
    for l in open(f):
        m=re.match(r"([0-9a-f]{8}) SAME \['(.*?)'",l)
        if m: own[m[1]]=m[2]
print(len(own),'of',len(R),'own names; changed', sum(P.get(r+'#self')!=n for r,n in own.items())); miss=0
for k,v in P.items():
    if k.endswith('#self') or k in R: continue
    for q in v:
        if q[1] in own and q[0]!=own[q[1]]: print('OUTSIDE',k,'->',q[1],q[0][:120]); miss+=1
print('outside users with another name:',miss); D=[(r,n) for r,n in own.items() if P.get(r+'#self')!=n]
open(f'{L}/in/{K}/names.txt','w').write(''.join(f'{r}={n}\n' for r,n in sorted(D)))
