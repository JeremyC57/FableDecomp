"""mistakes.py: each proving script is fed a deliberate mistake and must refuse it. Uses rows that are PROVEN when fed the truth."""
import sys,os; H=os.path.dirname(os.path.abspath(__file__)); sys.path[:0]=[H]
import final as F
from work import *
P=F.edits(); good=[a for a,v,*_ in RD('final.tsv') if v=='PROVEN' and a not in F.HR.R and a in P and len(P[a])==1 and P[a][0][1]=='use' and F.go(a,P[a])[0]=='PROVEN'][:6] if len(sys.argv)<2 else sys.argv[1:]
r=[]
for a in good[:4]:
    i,d,x,n=P[a][0]; w='??0CCharString@@QAE@XZ' if n!='??0CCharString@@QAE@XZ' and n.startswith('??') else re.sub(r'^\?(\w+)@',r'?\1Wrong@',n)
    v,nn,U,_=F.go(a,[(i,d,x,n)]); v2,n2,U2,_=F.go(a,[(i,d,x,w)])
    print('final.py',a,'truth:',v,'| wrong name %s:'%w[:50],v2,'|',n2[:140],'|',[u[2:] for u in U2][:1] if v2=='no edit' else ''); r.append(v=='PROVEN' and v2!='PROVEN')
# changed code: the edited text gets one more statement
import types
a=good[2]; ok0=RS.edit
def bad(t,*z,**k):
    t,o=ok0(t,*z,**k); i=t.rindex('return') if 'return' in t else None
    return (t[:i]+'++*(int*)0x1300000; '+t[i:] if i else t+'\nint extra(){return 5;}\n'),o
RS.edit=bad; rc=F.RC.edit; F.RC.edit=lambda t,x,n: (None,'')
v,n,_,_=F.go(a,P[a]); print('final.py',a,'changed code:',v,'|',n[:140]); r.append(v!='PROVEN'); RS.edit=ok0; F.RC.edit=rc
# thinall: the constructor row of another class
import thinall as TA
R={q['row']:q for q in TA.rows}
v=TA.trial(R['004c7000'],'004c6fb0'); w=TA.trial(R['004c7000'],'00903610'); print('thinall 004c7000 truth:',v[0],'| constructor row of another class:',w[0],w[1][:120]); r.append(v[0]=='PROVEN' and w[0]!='PROVEN')
for b in good[:4]: assert F.go(b,P[b])[0]=='PROVEN'     # the true text goes back into tmp/fin
assert TA.trial(R['004c7000'],'004c6fb0')[0]=='PROVEN'
print(sum(r),'of',len(r),'mistakes found')
