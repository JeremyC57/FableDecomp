# for each clear callee: the ~_List_base / ~list shaped bodies over it, with who calls them
import numpy as np,pickle,bisect,sys,collections
exec(open('idx.py').read().split("I=pickle")[0])
Z=np.load('rel.npz'); T=pickle.load(open('trk.pkl','rb'));K=sorted(T); src,tgt,op=Z['src'],Z['tgt'],Z['op']
code=lambda a,n:R.text[a-R.tlo:a-R.tlo+n]
owner=lambda x:K[bisect.bisect(K,'%08x'%x)-1]
g=collections.defaultdict(list)
for x,t in zip(src.tolist(),tgt.tolist()):
    a=x-3
    if a<R.tlo: continue
    c=code(a,24)
    if c[:3]==b'\x56\x8b\xf1' and (c[8:12]==b'\x8b\x36\x85\xf6' or c[8:11]==b'\xff\x36\xe8') : g[t].append(a)
for t,l in sorted(g.items()):
    s=T.get('%08x'%t,('',''))[0]
    if 'clear' in s or 'Clear' in s or len(sys.argv)>1:
        print('%08x'%t,s[:110])
        for a in sorted(l):
            m=tgt==a; print('    %08x E8 %d E9 %s %s %s'%(a,int((op[m]==0xe8).sum()),['%x'%q for q in src[m][op[m]==0xe9]],T.get('%08x'%a,('',''))[1],T.get('%08x'%a,('',))[0][:100]))
