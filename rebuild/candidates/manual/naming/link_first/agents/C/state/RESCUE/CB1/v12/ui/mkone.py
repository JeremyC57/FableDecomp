"""mkone.py: thunk and ??_G rows whose class has its destructor out of line: forced-inline constructor + file-local MakeOne -> try/t_ROW.cpp"""
import os,re
D=os.environ['L']+'/v12/ui/'; 
rd=lambda p:open(D+p,encoding='latin-1').read()
def ctor(a):
    t=rd('src/%s.cpp'%a); i=t.index('\nnamespace NUISystem {\n')+len('\nnamespace NUISystem {\n'); return t[i:t.rindex('}')].rstrip('\n')
def defs(a): return ''.join(l+'\n' for l in re.findall(r'(?m)^#(?:define FABLE|include).*$',rd('src/%s.cpp'%a)))
M={'0053e8c0':('CMenuEntry','0053dfe0'),'0053e8d0':('CMenuEntry','0053dfe0'),'0053e8e0':('CMenuEntry','0053dfe0'),
   '0054e1a0':('CFrontEndButton','0054e0b0'),'0054e1b0':('CFrontEndButton','0054e0b0'),'0054e1c0':('CFrontEndButton','0054e0b0'),
   '00550010':('CText','0054f5c0'),'00550020':('CText','0054f5c0')}
for a,(c,k) in M.items():
    s=rd('src.bak1/%s.cpp'%a); h=s[:s.index('#define FABLE')]
    d=''.join(l+'\n' for l in re.findall(r'(?m)^#(?:define FABLE|include).*$',s)) if c!='CText' else defs(k)
    if c=='CFrontEndButton': d=defs(k)
    d=d.replace('#include',"#include \"fable_compiler.h\"\n#include",1); t=ctor(k); t=t[t.index(c+'::'+c):]
    if t.count('}')>1: t=t[:t.index('\n}')+2]
    b='''namespace NUISystem {
// Scaffolding: MakeOne constructs one object, so that this unit writes the class's tables and with them the deleting destructor and its thunks. The constructor
// (0x%s) is expanded there and gives no copy of its own; the destructor stays a call.
FABLE_FORCEINLINE %s

namespace {
%s* MakeOne(long def)
{
    return new %s(def);
}
}
}
'''%(k.upper(),t,c,c)
    open(D+'try/t_%s.cpp'%a,'w',encoding='latin-1').write(h+d+b)
