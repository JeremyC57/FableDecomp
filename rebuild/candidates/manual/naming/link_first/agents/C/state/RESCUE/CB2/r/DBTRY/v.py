import sys
b='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/'; t=open(b+'C_PGUIDEF_1/e/00651b04.cpp').read(); P='#pragma optimize("s", on)\n'
def mk(n,defs,first=(),wrap=(),post=''):
    x=t; assert x.count(P)==1
    pre=''.join('#define %s\n'%d for d in defs)
    if first:   # headers compiled before the size mode: all switches first, then these headers, then the pragma
        i=x.index(P); j=x.index('#include "stlport/fable_containers.h"'); D=x[i+len(P):j]; x=x[:i]+pre+D+''.join('#include "%s"\n'%h for h in first)+P+x[j:]
    else: x=x.replace(P,P+pre)
    for h in wrap:
        a='#include "%s"\n'%h; assert x.count(a)==1,h; x=x.replace(a,'#pragma optimize("s", off)\n'+a+P)
    open(b+'DBTRY/%s.cpp'%n,'w').write(x+post)
E_='FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE'; B='FABLE_RETAIL_STLP_BITSET_TEST_SPEED_BODY'; BD='FABLE_RETAIL_STLP_BITSET_TEST_DECL'; V='FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27'; H='FABLE_RETAIL_CTHING_HASTC_SPEED_OWNER_PASS27'
mk('a1',[E_]); mk('a2',[BD]); mk('a3',[V],['stlport/fable_containers.h','engine/CVectorMap.h']); mk('a4',[H,BD]); mk('a5',[],(),['engine/CUserProfileManager.h']); mk('a6',[],(),['engine/CEnginePrimitiveHandle.h'])
F=['stlport/fable_containers.h','engine/CVectorMap.h']; W=['engine/CUserProfileManager.h','engine/CEnginePrimitiveHandle.h']
mk('b1',[E_,BD,V],F,W); mk('b2',[E_,B,V],F,W); mk('b3',[E_,BD,V],F,W,'#pragma optimize("s", off)\n')
