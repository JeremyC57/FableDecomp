"""batch.py <n of parts> <part> [limit]: rowfix on every row with a wrong table; work/fix/<addr>.pkl"""
import sys,os,pickle,collections,random
import rowfix as F
rows=sorted(o for o,z in F.EM.items() if any(v!='right' for v in z.values()))
if len(sys.argv)>3: random.seed(int(sys.argv[2])); rows=random.sample(rows,int(sys.argv[3]))
os.makedirs(F.R+'fix',exist_ok=True); c=collections.Counter(); w=collections.Counter(); ex={}
import re
for o in rows:
    p=F.R+'fix/'+o+'.pkl'
    z=F.fix(o); pickle.dump(z,open(p,'wb'))
    c[z['ok']]+=1; k=re.sub(r"'[^']*'",'X',z['why'])[:110]; w[k]+=1; ex.setdefault(k,[]).append((o,z['why'][:230]))
print(len(rows),c)
for k,n in w.most_common(45): print(n,k,'|',ex[k][0])
