import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/pr')
from p7 import *
A='00ef6fe0'
def pre(t,x): return t.replace('inline void NScript::CPersonalScript_EmptyScript::CLeader::Main()',x+'inline void NScript::CPersonalScript_EmptyScript::CLeader::Main()')
if __name__=='__main__':
    J=[]
    for n in (4,5,6):
        b=m(n)
        for q in ('G','D','GD','TG'):
            J.append(('9_%d%s'%(n,q),A,pre(b,''.join(Q[c] for c in q)),F0))
    rep(J)
