# whoref.py KIT|OBJ ROW SYMBOL...: which sections of the row's new object refer to each symbol, followed up to the root
import sys,os
sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/coordinator']
import decl_check as DC
K,r,*S=sys.argv[1:]; p=K if K.endswith('.obj') else f"{os.environ['L']}/b/{K}/_work/obj/{r}.new.obj"; s,y=DC.read(p); D=DC._key(s)
def up(x,d,seen):
    for k,i in D.items():
        if k[1].startswith('.debug') or k[2] in seen: continue
        if any(y[j]['name'] in(x,x.replace('??_G','??_E')) for o,j,t in s[i]['rel']): print('  '*d,k[2],s[i]['size']); up(k[2] if isinstance(k[2],str) else '#',d+1,seen|{k[2]})
for x in S: print(x); up(x,1,{x})
