"""inval.py OLD_DECIDE: drops results of rows that touch a home whose standing name changed, and rows with a manual edit that are not proven yet"""
import sys; sys.path.insert(0,'.')
from base import *; import manual
O={r['addr']:r['P'] for r in tsv(sys.argv[1])}; N={r['addr']:r for r in tsv(ME+'/data/decide.tsv')}; ch={a for a in N if N[a]['P']!=O.get(a)}
import pickle; FX=pickle.load(open(ME+'/data/facts.pkl','rb'))
p=ME+'/data/results.tsv'; L=open(p).read().split('\n'); K=[L[0]]; d=0
for l in L[1:]:
    if not l: continue
    f=l.split('\t'); x=FX.get(f[0]); touch=f[0] in ch or x and any('%08x'%t in ch for ts in x[1].values() for t in ts)
    if touch or (f[0] in manual.M and f[1]!='PROVEN'): d+=1
    else: K.append(l)
open(p,'w').write('\n'.join(K)+'\n'); print(len(ch),'homes changed',d,'rows dropped')
