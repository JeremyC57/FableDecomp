R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_ALIVESLOT_1/'
C='#define FABLE_RETAIL_CISTHINGALIVE_CALLED_THING_COPY\n'; I='#include "engine/CIsThingAlive.h"\n'
for a in ('00da6d50','00da7830'):
    s=open(R+'v/'+a+'.ga.cpp',encoding='latin-1').read(); assert C in s
    X=lambda kw,d: ('#pragma inline_depth(%d)\n'%d if d is not None else '')+kw+' NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }\n'+('#pragma inline_depth()\n' if d is not None else '')
    for k,(kw,d) in {'p':('inline',None),'q':('FABLE_FORCEINLINE',None),'r':('FABLE_FORCEINLINE',1),'s':('inline',1)}.items():
        open(R+'v/%s.g%s.cpp'%(a,k),'w',encoding='latin-1').write(s.replace(C,'').replace(I,I+X(kw,d)))
