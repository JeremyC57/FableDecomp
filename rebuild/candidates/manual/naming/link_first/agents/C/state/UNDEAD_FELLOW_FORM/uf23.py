import sys,os,re,subprocess
sys.path.insert(0,os.environ['S']+'/tmp1/mv')
from uf22 import *
def late1(t,n,where):
    i=t.index('CSpawnedFunc1(\n'); j=t.index(Y,i); t=t[:j]+'#pragma inline_depth(%d)\n'%n+t[j+len(Y):]
    k=t.index('namespace NScript {\nvoid CPersonalScript_EmptyScript::CUndeadFellow::Main',j)
    if where=='ns': return t[:k]+'namespace NScript {\n'+Y+t[k+len('namespace NScript {\n'):]
    b=t.index('{\n',k+len('namespace NScript {\n')); return t[:b+2]+Y+t[b+2:]
if __name__=='__main__':
    J=[]
    for nm,sw in (('X',A+D+X+PD),('B',A+D+X+PD+BD)):
        t='#define BUD\n'+ret(HEAD%(sw,AN+SP(0)))
        for n in (1,2):
            for w in ('ns','in'): J.append(('u23_%s%d%s'%(nm,n,w),late1(t,n,w),P+['/d2vol8'],[]))
        J.append(('u23_%s1ns_e0'%nm,late1(t,1,'ns')+'\n#pragma inline_depth(0)\n',P+['/d2vol8'],[]))
    rep(J)
