import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/ec')
from ec import *
M='// Fable.exe expands both at this row'
MN='void NScript::CPersonalScript_EmptyScript::CLeader::Main()'
def pre(t,x): return t.replace(M,x+'\n'+M)
def bef(t,x): return t.replace(MN,x+'\n'+MN)
def end(t,x): return t.replace('    long marker = 1;\n','    long marker = 1;\n'+x+'\n')
D='void ZProbe(CScriptThing* p) { p->CScriptThing::~CScriptThing(); }'
G='CScriptThing* ZProbe(const CScriptThing& p) { return new CScriptThing(p); }'
IF='    if (false) Me.CScriptThing::~CScriptThing();'
J=[]
T=['/d2inlT56']
i=inl(SRC); f=nod1(SRC)
for n,b in (('i',i),('f',f),('f1',SRC)):
    J.append((n+'_T',b,F0+T))
    J.append((n+'_Dpre',pre(b,D),F0+T)); J.append((n+'_Dbef',bef(b,D),F0+T))
    J.append((n+'_Gpre',pre(b,G),F0+T)); J.append((n+'_IF',end(b,IF),F0+T))
rep(J)
