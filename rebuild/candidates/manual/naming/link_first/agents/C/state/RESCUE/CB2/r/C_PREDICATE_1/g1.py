import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_PREDICATE_1'); from grid import *
C=[]
for a in ('00ef6f40','00ef6fe0','00ef7060'):
    t=open(R+'e/%s.cpp'%a).read(); I='#include "engine/CScriptThing.h"\n'
    for s in ('','FABLE_RETAIL_CISTHINGALIVE_DTOR_OWNER_P50','FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_INCLASS_MAIN_PASS30','FABLE_RETAIL_CISTHINGALIVE_BANDIT_OWNERS_PASS27'):
        for b in ('','inline CScriptThing::~CScriptThing() {}\n'):
            C.append(('g1/%s_%s_%d'%(a,s[-6:],bool(b)),t.replace(I,(('#define %s\n'%s) if s else '')+I+b),[]))
go('g1',C)
