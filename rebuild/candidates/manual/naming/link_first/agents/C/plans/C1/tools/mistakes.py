"""mistakes.py: deliberate mistakes for final.py, held.py and join/copies accounting; each must be reported."""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0])
from rig import *; import final,causes
P=final.plan(); a='00dd8d20'; real=C0=causes.C['SCRIPTDTOR']['edit']
print('control',final.run(a,P)[0])
causes.C['SCRIPTDTOR']['edit']=lambda a,s,f:s+'\n'; print('edit without effect ->',final.run(a,P)[0])
def wrong(a,s,f):
    n=real(a,s,f); L=leafline(n); return L
def leafline(n):
    k=n.rindex('    return CCountedPointer'); return n[:k]+'    if (!data) return CCountedPointer<CEntityScriptBase>(0);\n'+n[k:]
causes.C['SCRIPTDTOR']['edit']=wrong; r=final.run(a,P); print('own body changed ->',r[0],r[2][:80]); causes.C['SCRIPTDTOR']['edit']=real
m=P[a]['SCRIPTDTOR'][0]; good=final.homef(m); bad=F(); bad.masked=bytes([good.masked[0]^1])+good.masked[1:]; bad.rel=good.rel; bad.n=good.n; final._h[m]=bad
print('home with one other byte ->',final.run(a,P)[0]); bad.masked=good.masked; bad.rel=[(r[0],r[1],'??1Planted@@QAE@XZ',r[3]) if r[1]==20 else r for r in good.rel]
print('home with another callee ->',final.run(a,P)[0]); final._h[m]=good; print('restored ->',final.run(a,P)[0])
import held as H
base=ROOT.replace(ROOT,'/home/user/FableDecomp')+'/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv'; t=ME+'/tmp/claims_test.tsv'
s=open(base,encoding='utf-8',errors='replace').read(); L=[l for l in s.splitlines() if l.count('\t')>=5 and '\tclaimed\t' in l][-1].split('\t'); L[0]='2026-12-24'; 
hdr=s.splitlines()[0].split('\t'); print('claims columns',hdr[:6])
L=[('0x00dd8d20' if hdr[i]=='item' else x) for i,x in enumerate(L)]
open(t,'w').write(s.rstrip('\n')+'\n'+'\t'.join(L)+'\n'); n=H.K.newest([t]); q=n.get(a); print('planted claim ->',q[4] if q else 'NOT FOUND','; before:',(H.K.newest([base]).get(a) or ['','','','','none'])[4]); os.remove(t)
