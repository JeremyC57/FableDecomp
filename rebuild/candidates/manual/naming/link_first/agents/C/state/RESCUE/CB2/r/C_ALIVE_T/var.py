import sys,re
a,v,o=sys.argv[1:]; t=open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SCRIPTHANDLE_4/e/%s.cpp'%a,encoding='latin-1').read()
t=t.replace('#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE\n','')
if v=='2': t=t.replace('#pragma inline_depth(1)','#pragma inline_depth(2)')
if v=='3': t=t.replace('#pragma inline_depth(1)\n','').replace('#pragma inline_depth()\n','',1)
open(o,'w',encoding='latin-1').write(t)
import re
if v in '45':
    t=re.sub(r'(?s)#pragma inline_depth\(1\)\ninline NScript::CIsThingAlive::CIsThingAlive.*?#pragma inline_depth\(\)\n','',t)
    t=t.replace('#define FABLE_RETAIL_NSCRIPT\n','#define FABLE_RETAIL_NSCRIPT\n#define FABLE_RETAIL_%s\n'%{'4':'CISTHINGALIVE_BANDIT_OWNERS_PASS27','5':'BATTLE_MINION_MEMBERS'}[v],1)
    open(o,'w',encoding='latin-1').write(t)
if v=='6':
    t=t.replace('#pragma inline_depth(1)\n','').replace('#pragma inline_depth()\n','',1).replace('#define FABLE_RETAIL_HAUNTED_THING_MEMBERS_PASS31\n','')
    open(o,'w',encoding='latin-1').write(t)
