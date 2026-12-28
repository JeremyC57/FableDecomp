import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/ec')
from ec import *
MN='void NScript::CPersonalScript_EmptyScript::CLeader::Main()'
M='// Fable.exe expands both at this row'
SW='#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31\n'
B='inline CScriptThing::~CScriptThing() {}\n'
b=inl(SRC); J=[]
FL=F0+['/d2inlT56','/d2inlS200']
for n,o in (('toff','"t", off'),('s','"s", on'),('gt0','"gt", off')):
    P='#pragma optimize(%s)\n'%o; R='#pragma optimize("", on)\n'
    J.append(('4%s_top'%n,b.replace(SW,'').replace(M,B+P+'class CSep;\n'+R+M),FL))
    J.append(('4%s_top2'%n,b.replace(SW,'').replace(M,P+B+'class CSep;\n'+R+M),FL))
    J.append(('4%s_end'%n,b+'\n'+P,FL))
rep(J)
