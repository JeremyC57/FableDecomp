import re
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_ALIVESLOT_1/'
N='#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE\n'; P='#define FABLE_RETAIL_CISTHINGALIVE_DTOR_OWNER_P50\n'; E='#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31\n'
D='#ifdef _MSC_VER\n#pragma inline_depth(0)\n#endif\n%s NScript::CIsThingAlive::~CIsThingAlive() { }\n#ifdef _MSC_VER\n#pragma inline_depth()\n#endif\n'
for a in ('00da6d50','00da7830'):
    s=open(R+'e/'+a+'.cpp',encoding='latin-1').read(); assert N in s and P in s
    I='#include "engine/CIsThingAlive.h"\n'
    V={'a':s.replace(N,E),'b':s.replace(N,'')}
    for k,b in list(V.items()):
        V[k+'d']=b.replace(P,'').replace(I,I+D%'inline'); V[k+'f']=b.replace(P,'').replace(I,I+D%'FABLE_FORCEINLINE')
    for k,t in V.items(): open(R+'v/%s.g%s.cpp'%(a,k),'w',encoding='latin-1').write(t)
