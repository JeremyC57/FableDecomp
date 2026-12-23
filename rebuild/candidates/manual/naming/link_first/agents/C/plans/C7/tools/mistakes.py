"""mistakes.py: each check must refuse a deliberate mistake.
 1 wrong name (one letter) asked for: prove says 'binds' / 'self is'; 2 changed code: object differs; 3 a callee renamed to another landed home's name: refused; 4 decide: an unknown PDB name in Z trips the assert"""
import sys; sys.path[:0]=['.','pylib']
from base import *; import run
run.prove=run.prove_
R={r['row']:r for r in tsv(ME+'/data/results.tsv')}
a=next(x for x,r in R.items() if r['verdict']=='PROVEN' and r['tasks'].startswith('use:') and 'family' not in r['ops'] and os.path.exists(ME+'/proven/%s.cpp'%x) and re.search(r'\+ \w|\) *;',open(ME+'/proven/%s.cpp'%x).read()))
t=open(ME+'/proven/%s.cpp'%a).read(); T=run.tasks(a); print(a,'right       :',run.prove(a,t,T)[0])
s,X,P,h=T[0]; print(a,'wrong name  :',run.prove(a,t,[(s,X,P[:3]+'x'+P[3:],h)]+T[1:]))
f=run.FX[a]; run.FX[a]=(f[0],{k:[z+16 for z in v] for k,v in f[1].items()}); print(a,'wrong target:',run.prove(a,t,[(s,X,P,'%08x'%(int(h,16)+16))]+T[1:])); run.FX[a]=f
i=t.rindex(';'); u=t[:i]+'; __asm nop'.replace('__asm nop','(void)0')+t[i:]; print(a,'no-op edit  :',run.prove(a,u,T)[0])
m=re.search(r'\n\{\n',t[::-1]) and None
k=t.rindex(';'); k0=max(t.rfind('\n',0,k),t.rfind('{',0,k))
u=t[:k0+1]+' *(volatile int*)0x1 = 1;\n'+t[k0+1:]      # a store more than retail (test text only, never handed back)
print(a,'changed code:',run.prove_(a,u,T)[:2])
# a callee that is right now, renamed to a wrong name, must read 'worse'
import facts
T2=T; b=next((s,ts) for s,ts in run.FX[a][1].items() if s!=T[0][1]) if len(run.FX[a][1])>1 else None; print('other callee:',b)
if b:
    sv=run.FIN.get('%08x'%list(b[1])[0]); run.FIN['%08x'%list(b[1])[0]]=b[0]; nm=re.match(r'\?+(\w+)@',b[0])
    if nm and re.search(r'\b%s\b'%nm[1],t): u=re.sub(r'\b%s\b'%nm[1],nm[1]+'_wrong',t); print(a,'wrong callee:',run.prove_(a,u,T)[:2])
# decide: the byte-twin scan finds its own planted pair and no pair when one byte differs
import twins; print('twin scan   :',[hex(z) for z in twins.scan('009f0e30',0x4000)[1]],twins.norm(0x9f0e30,66)==twins.norm(0x9f0e31,66))
# entries: the count check notices a lost entry
import entries; O=entries.state(); print('entries     :',len(O),len(O[1:])==562)
