import sys,os,re,subprocess
sys.path.insert(0,os.environ['S']+'/tmp1/mv')
from uf18 import *
Y='#pragma inline_depth()\n'
def late(t,where):
    i=t.index('CSpawnedFunc1(\n'); j=t.index(Y,i); t=t[:j]+t[j+len(Y):]
    k=t.index('namespace NScript {\nvoid CPersonalScript_EmptyScript::CUndeadFellow::Main',j)
    if where=='ns': return t[:k]+'namespace NScript {\n'+Y+t[k+len('namespace NScript {\n'):]
    if where=='cls': return t[:k]+'class CSep;\n'+Y+t[k:]
    if where=='in':
        b=t.index('{\n',k+len('namespace NScript {\n')); return t[:b+2]+Y+t[b+2:]
    if where=='s1':
        c=t.index('SetPredicate(',k); c=t.rindex('\n',0,c)+1; return t[:c]+Y+t[c:]
if __name__=='__main__':
    J=[]
    for nm,sw in (('X',A+D+X+PD),('B',A+D+X+PD+BD)):
        t='#define BUD\n'+ret(HEAD%(sw,AN+SP(0)))
        for w in ('ns','cls','in','s1'):
            J.append(('u22_%s%s_v8'%(nm,w),late(t,w),P+['/d2vol8'],[]))
    t='#define BUD\n'+ret(HEAD%(A+D+X+PD,SP(0)))
    J.append(('u22_noAN_ns',late(t,'ns'),P+['/d2vol8'],[]))
    rep(J)
