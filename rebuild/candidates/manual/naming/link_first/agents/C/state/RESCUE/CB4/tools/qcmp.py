"""qcmp.py HOME:ROW...: copy of HOME's own function (// Leaf of q/HOME.cpp) in q/ROW.n.obj against q/HOME.n.obj: bytes and relocation names"""
import os,sys,re; L,LT=(os.environ[k] for k in('L','LT')); sys.path[:0]=[LT+'/naming_batch',LT+'/coordinator']
import decl_check as DC
def secs(p):
    s,y=DC.read(p); return {k[2]:(s[i]['raw'],[(r[0],r[2],y[r[1]]['name']) for r in s[i]['rel']]) for k,i in DC._key(s).items() if isinstance(k[2],str) and k[1].startswith('.text')}
for q in sys.argv[1:]:
    h,r=q.split(':'); n=re.search(r'^// Leaf: (\S+)',open(f'{L}/q/{h}.cpp').read(),re.M)[1]; a=secs(f'{L}/q/{h}.n.obj').get(n); b=secs(f'{L}/q/{r}.n.obj').get(n)
    print(h,r,'EQUAL' if a and a==b else ('DIFF',a and a[0].hex(),b and b[0].hex(),a and a[1],b and b[1]))
