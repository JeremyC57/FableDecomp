import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/pr')
from pr import *
A='00ef6fe0'
CC='#include "engine/CCountedPointer.h"\n'
SA='#define FABLE_RETAIL_EMPTY_SCRIPT_ALIVE_CTOR_PASS31\n'; SB='#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR\n'; SC='#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31\n'
LT='inline CScriptThing::~CScriptThing() { }\n'
def t(sw,extra,pre='',tail='',noend=0,a=A):
    x=SRC[a].replace(CC,sw+CC).replace(INC,INC+extra+pre)
    if noend: x=re.sub(r'template void End\(.*\n','',x)
    return x+tail
if __name__=='__main__':
    J=[]
    for n,sw,ex in (('A','',''),('SA',SA,''),('SB',SB,''),('SC',SC,''),('I','',IA),('SA_I',SA,IA),('SB_I',SB,IA),('SC_I',SC,IA),('LT','',LT),('I_LT','',IA+LT),('LT_I','',LT+IA)):
        J.append((n,A,t(sw,ex),F0))
    rep(J)
