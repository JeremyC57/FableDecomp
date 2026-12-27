import subprocess,re
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'
def get(r):
    f=subprocess.run('git ls-files "rebuild/src/compiled/*_%s.cpp"'%r,shell=True,capture_output=True,text=True).stdout.strip()
    return subprocess.run(['git','show','HEAD:'+f],capture_output=True,text=True,errors='surrogateescape').stdout
def ed(r,out,*prs,src=None):
    t=open(src,errors='surrogateescape').read() if src else get(r)
    for a,b in prs: assert t.count(a)==1,(r,a,t.count(a)); t=t.replace(a,b)
    open(out,'w',errors='surrogateescape').write(t)
I=L+'in/C_SIG_3/src/'
D='    CCreatureAction_PickUpThingAtTable(CThingCreatureBase* owner, CThing* thing, const CCharString& animation, long kind);'
N='    CCreatureAction_PickUpThingAtTable(CThingCreatureBase& owner, CThing& thing, const CCharString& animation, NCreatureMode::EMode mode);'
INC=('#include "fable_string.h"\n','#include "fable_string.h"\n#include "engine/NCreatureMode.h"   // EMode\n')
ed('00947b70',I+'00947b70.cpp',(D,N),INC,('(&owner, &thing, AnimationName(), 39)','(owner, thing, AnimationName(), (NCreatureMode::EMode)39)'))
p=L+'in/C_SIG_1/src/00922ee0.cpp'; b=L+'r/00922ee0.sig1.cpp'
import os,shutil
if not os.path.exists(b): shutil.copy(p,b)
t=open(b).read(); m=re.search(r': CCreatureAction_PickUpThingAtTable\(([^,]*), ([^,]*), AnimationName\(\), 0\)',t); print(m.group(0))
ed('00922ee0',p,(D,N),INC,(m.group(0),': CCreatureAction_PickUpThingAtTable(owner, thing, AnimationName(), NCreatureMode::MODE_NULL)'),src=b)
ed('00967930',I+'00967930.cpp',(D.replace('kind','mode'),N),('(owner, jug, PickUpJugAnimationName(), 0x29)','(*owner, *jug, PickUpJugAnimationName(), (NCreatureMode::EMode)0x29)'),('#include "engine/CThing.h"\n','#include "engine/CThing.h"\n#include "engine/NCreatureMode.h"   // EMode\n'))
ed('0096c9a0',I+'0096c9a0.cpp',('enum EPickUpMode { PICK_UP_MODE_28 = 0x28 };\n','#include "engine/NCreatureMode.h"   // EMode\n'),('CCreatureAction_PickUpThingAtTable(CThingCreatureBase* creature, CThing* thing, const CCharString& anim,\n        EPickUpMode mode)','CCreatureAction_PickUpThingAtTable(CThingCreatureBase& creature, CThing& thing, const CCharString& anim,\n        NCreatureMode::EMode mode)'),('(creature, food, "ST_SAT_EATING_INTO", PICK_UP_MODE_28)','(*creature, *food, "ST_SAT_EATING_INTO", (NCreatureMode::EMode)0x28)'))
ed('0097fa00',I+'0097fa00.cpp',('CCreatureAction_PlayAnimation(CThingAICreature* creature, CAnimationEntry* animation,','CCreatureAction_PlayAnimation(CThingCreatureBase& creature, const CAnimationEntry& animation,'),('CCreatureAction_PlayAnimation(GetCreature(), animation, CSoundPair()','CCreatureAction_PlayAnimation((CThingCreatureBase&)*GetCreature(), *animation, CSoundPair()'),('class CAnimationEntry;\n','class CAnimationEntry;\nclass CThingCreatureBase;   // base of CThingAICreature\n'))
ed('00843c10',I+'00843c10.cpp',('long group, long priority); public:   // 0x008428B0','long group, long priority);   // 0x008428B0'),('    CCreatureAction_PlayIntoLoopOutOfAnimation(CThingCreatureBase* owner, const CCharString& animName,\n        bool useAnimationMovement, long group, long priority);   // 0x00842960\n','    CCreatureAction_PlayIntoLoopOutOfAnimation(CThingCreatureBase& owner, const CCharString& animName,\n        bool useAnimationMovement, long group, long priority);   // 0x00842960\npublic:\n'),('CCreatureAction_PlayIntoLoopOutOfAnimation(GetCreature(), OutOfAnimName','CCreatureAction_PlayIntoLoopOutOfAnimation(*GetCreature(), OutOfAnimName'))
