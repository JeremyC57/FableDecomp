import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/ec')
from ec import *
M='// Fable.exe expands both at this row'
SW='#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31\n'
B='inline CScriptThing::~CScriptThing() {}\n'
b=inl(SRC); J=[]
for n,o in (('a','"a", on'),('w','"w", on'),('p','"p", on'),('yoff','"y", off'),('goff','"g", off'),('aw','"aw", on')):
    P='#pragma optimize(%s)\n'%o; R='#pragma optimize("", on)\n'
    J.append(('5%s_thing'%n,b.replace(SW,'').replace(M,P+B+'class CSep;\n'+R+M),F0))
    x=b.index('void NScript::CPersonalScript_EmptyScript::CLeader::Main()'); i=b.index('FABLE_FORCEINLINE NScript::CIsThingConscious::CIs')
    J.append(('5%s_cons'%n,b[:i]+P+b[i:x]+'class CSep;\n'+R+b[x:],F0))
rep(J)
