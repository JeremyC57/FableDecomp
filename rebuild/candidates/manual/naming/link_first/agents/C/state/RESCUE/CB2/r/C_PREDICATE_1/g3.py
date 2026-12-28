import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_PREDICATE_1'); from grid import *
C=[]; I='#include "engine/CScriptThing.h"\n'
for a in ('00ef6f40','00ef6fe0'):
    t=open(R+'e/%s.cpp'%a).read()
    for s in ('P50','IN'):
        d='#define FABLE_RETAIL_CISTHINGALIVE_DTOR_OWNER_P50\n' if s=='P50' else '#define FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_INCLASS_MAIN_PASS30\n'
        for b in (0,1):
            for f in ['/d2inlT%d'%x for x in (1,5,10,20,30,40,50,60,80,100,150)]+['/d2inlS%d'%x for x in (10,40,80,150)]:
                C.append(('g3/%s_%s_%d_%s'%(a,s,b,f[3:]),t.replace(I,d+I+('inline CScriptThing::~CScriptThing() {}\n' if b else '')),[f]))
go('g3',C,4)
