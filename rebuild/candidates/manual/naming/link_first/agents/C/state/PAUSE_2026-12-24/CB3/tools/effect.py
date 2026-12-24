# effect.py KIT: every section except debug data of each row's object before and after: which functions or data changed, are gone or new; counts over the rows
import os,sys,glob,collections; L,LT=os.environ['L'],os.environ['LT']; sys.path[:0]=[LT+'/naming_batch',LT+'/coordinator']
import decl_check as DC
from objeq_rename import N
K=sys.argv[1]; P=f'{L}/b/{K}/_work/obj/'
def sect(p):
    s,y=DC.read(p); d={}
    for k,i in DC._key(s).items():
        if k[1].startswith('.debug'): continue
        d[k]=(s[i]['size'],s[i].get('sel'),s[i]['raw'],tuple((o,t,N(y[j]['name']) if y[j]['name'][0]!='$' else '$') for o,j,t in s[i]['rel']))
    return d
n=collections.Counter(); same=0
for r in open(os.environ['KITS']+f'/{K}/rows.txt').read().split():
    h,w=sect(P+r+'.head.obj'),sect(P+r+'.new.obj'); c=0
    for k in set(h)|set(w):
        if h.get(k)!=w.get(k): c+=1; n[('gone' if k not in w else 'new' if k not in h else 'changed',str(k[2]))]+=1
    same+=not c
print(K,'rows with no changed section',same); [print(v,*k) for k,v in sorted(n.items(),key=lambda x:-x[1])]
