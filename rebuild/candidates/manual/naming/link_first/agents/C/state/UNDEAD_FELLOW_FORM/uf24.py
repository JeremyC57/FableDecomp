import sys,os,re,subprocess
sys.path.insert(0,os.environ['S']+'/tmp1/mv')
from uf22 import *
def st(t,a,b):
    # state a directly behind the constructor, then a neutral declaration, then state b, then a declaration, then normal
    i=t.index('CSpawnedFunc1(\n'); j=t.index(Y,i)
    k=t.index('namespace NScript {\nvoid CPersonalScript_EmptyScript::CUndeadFellow::Main',j)
    p=lambda n:'#pragma inline_depth(%d)\n'%n if n is not None else Y
    return t[:j]+p(a)+t[j+len(Y):k]+'class CSep;\n'+p(b)+'class CSep2;\n'+Y+t[k:]
if __name__=='__main__':
    J=[]
    for nm,sw in (('X',A+D+X+PD),('B',A+D+X+PD+BD)):
        t='#define BUD\n'+ret(HEAD%(sw,AN+SP(0)))
        for a,b in ((1,None),(1,1),(0,1),(1,0),(2,None),(None,1)): J.append(('u24_%s%s%s'%(nm,a,b),st(t,a,b),P+['/d2vol8'],[]))
    rep(J)
