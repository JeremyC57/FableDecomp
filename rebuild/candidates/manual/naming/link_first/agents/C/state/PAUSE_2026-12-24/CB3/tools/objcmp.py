# objcmp.py KITOUT : HEAD object against new object of each row: which text sections went, came or changed, and by which call names
import sys,os,collections; sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/coordinator']
import decl_check as DC
from objeq_rename import N
O=sys.argv[1]; C=collections.Counter(); ex={}
def sect(p):
    s,y=DC.read(p); d={}
    for k,i in DC._key(s).items():
        x=s[i]
        if k[1].startswith('.debug'): continue
        d[k]=(x['size'],x['raw'],[(o,t,N(y[j]['name']) if not y[j]['name'].startswith('$') else '$') for o,j,t in x['rel']])
    return d
lead=lambda k:k[2] if isinstance(k[2],str) else (k[2][1] if isinstance(k[2],tuple) else str(k[2]))
for l in open(O+'/OWNERS.tsv').read().splitlines()[1:]:
    a,leaf=l.split('\t')[:2]; H,Q=(sect(f'{O}/_work/obj/{a}.{w}.obj') for w in('head','new')); res=[]
    for k in sorted(set(H)|set(Q),key=str):
        if H.get(k)==Q.get(k): continue
        s=lead(k); w='gone' if k not in Q else 'new' if k not in H else 'changed'
        cls='OWN' if s==N(leaf) else '??_G' if s.startswith('??_G') else '??_7' if s.startswith('??_7') else '??1' if s.startswith('??1') else s[:40]
        d=''
        if w=='changed': d='bytes' if (H[k][0],H[k][1])!=(Q[k][0],Q[k][1]) else 'names '+'->'.join(['|'.join(sorted({r[2] for r in H[k][2]}-{r[2] for r in Q[k][2]})),'|'.join(sorted({r[2] for r in Q[k][2]}-{r[2] for r in H[k][2]}))])
        import re
        d=re.sub(r'\?\?1(?!CEntityScriptBase)[^>|]*?@@UAE@XZ','??1<own class>',d)
        res.append((w,cls,k[1],d)); ex.setdefault((w,cls,k[1],d),[]).append(a)
    C[tuple(res)]+=1
for k,v in ex.items(): print(len(v),k,v[:4])
print('no difference',C[()],'of',sum(C.values()))
