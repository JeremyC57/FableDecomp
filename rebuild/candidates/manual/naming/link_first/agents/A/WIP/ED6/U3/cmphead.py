"""cmphead.py : every (row, home) pair of w/U3A (+ 009b7b10 from w/U3p) against HEAD's objects (w/U3H, w/U3Hh)"""
import re,collections
def rd(*P):
    d={}
    for p in P:
        for l in open(p):
            f=l.split()
            if len(f)>5 and f[1] in('copy','strong'): d[f[0],f[4],f[-1]]=(f[1],f[2],'EQUAL' if f[5]=='EQUAL' else 'DIFFERS',re.sub(r'\?A0x[0-9a-f]{8}','?A0x#',' '.join(x for x in f[6:-1] if x!='at')))
            elif 'STRONG' in f or 'NO' in f: print('UNCOMPARED',p,l.strip()[:120])
    return d
h,t=rd('w/U3H/own.txt','w/U3Hh/own.txt'),rd('w/USED3A/own.txt','w/U3p/own.txt'); rows=set(k[0] for k in t)
print('rows',len(rows),'pairs',len(t),'equal',sum(v[2]=='EQUAL' for v in t.values()))
own={k[0]:v for k,v in t.items() if k[0]==k[1]}; print('own equal',sum(v[2]=='EQUAL' for v in own.values()),'of',len(rows),'| without own line',sorted(rows-set(own)),'| not equal',[a for a,v in own.items() if v[2]!='EQUAL'])
bt=lambda k,v:(v[3]!='targets ok' and not v[3].startswith('EQUAL'))
print('own with target remark not the same as HEAD',[a for a,v in own.items() if v[3]!='targets ok' and h.get([k for k in t if k[0]==a==k[1]][0],(0,0,0,''))[3]!=v[3]])
R=lambda f:[(k,t.get(k),h.get(k)) for k in sorted(set(t)|set(h)) if f(t.get(k),h.get(k))]
d=lambda v:v is not None and v[2]=='DIFFERS'
for name,f in(('CURED (differed at HEAD; now equal or not in the object)',lambda a,b:d(b) and not d(a)),('STILL DIFFERS',lambda a,b:d(a) and d(b)),('WORSE: equal at HEAD',lambda a,b:d(a) and b is not None and not d(b)),('NEW: not in the object at HEAD',lambda a,b:d(a) and b is None)):
    L=R(f); print('##',name,len(L)); 
    for k,a,b in L: print('  ',k[0],k[1],'now',a and (a[1],a[2]),'HEAD',b and (b[1],b[2]),k[2][:50])
