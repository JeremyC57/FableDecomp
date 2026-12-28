import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/ec')
from ec import *
MN='void NScript::CPersonalScript_EmptyScript::CLeader::Main()'
SW='#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31\n'
assert SW in SRC
def bef(t,x): return t.replace(SW,'').replace(MN,x+'\n'+MN)
B='inline CScriptThing::~CScriptThing() {}\n'
BF='FABLE_FORCEINLINE CScriptThing::~CScriptThing() {}\n'
SEP='class CSep;\n'
J=[]
for n,b in (('i',inl(SRC)),('f',nod1(SRC)),('f1',SRC)):
    J.append((n+'_B',bef(b,B),F0)); J.append((n+'_SB',bef(b,SEP+B+SEP),F0)); J.append((n+'_BF',bef(b,BF),F0))
    J.append((n+'_end',b.replace(SW,'')+'\n'+B,F0))
rep(J)
