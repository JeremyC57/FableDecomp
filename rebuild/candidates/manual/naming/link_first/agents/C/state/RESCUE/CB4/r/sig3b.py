import re
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; I=L+'in/C_SIG_3/src/'
import shutil,glob
for f in glob.glob(L+'r/sig3src.bak/*.cpp'): shutil.copy(f,I)
G='''protected:
    static const CAnimationEntry& __fastcall GetRandomAnimFromName(const CThingCreatureBase& creature, const CCharString& name);   // 0x006924B0
public:
'''
B='    CCreatureActionBase(CThingCreatureBase& owner, float a'
def ed(r,leaf,*prs):
    p=I+r+'.cpp'; t=open(p,errors='surrogateescape').read()
    for a,b in prs:
        n=t.count(a); assert n>=1,(r,a); t=t.replace(a,b)
    t,n=re.subn(r'(?m)^// Leaf:.*$','// Leaf: '+leaf,t,count=1)
    open(p,'w',errors='surrogateescape').write(t)
O='CThingCreatureBase* owner'; R='CThingCreatureBase& owner'
ed('00842570','??0CCreatureAction_PlayAnimation@@QAE@AAVCThingCreatureBase@@ABVCAnimationEntry@@ABVCSoundPair@@_N33JJ@Z',(O+', CAnimationEntry* animation',R+', const CAnimationEntry& animation'),('(*owner, -1.0f, 1.0f, *animation,','(owner, -1.0f, 1.0f, animation,'))
ed('008d5200','??0CCreatureAction_FireMissileTest@@QAE@AAVCThingCreatureBase@@ABVCThing@@JABVCAnimationEntry@@MJJ@Z',(O+', const CThing* target,',R+', const CThing& target,'),('  CAnimationEntry* animation, float speed','  const CAnimationEntry& animation, float speed'),('(*owner, -1.0f, speed, *animation,','(owner, -1.0f, speed, animation,'),('PTarget(target)','PTarget(&target)'))
ed('008d5280','??0CCreatureAction_FireMissileTest@@QAE@AAVCThingCreatureBase@@JABVCAnimationEntry@@MJJ@Z',(O,R),('  CAnimationEntry* animation, float speed','  const CAnimationEntry& animation, float speed'),('(*owner, -1.0f, speed, *animation,','(owner, -1.0f, speed, animation,'))
AI='CThingAICreature& owner'
for r,n,m in (('00843840','FillBucket','PCreatureFilling'),('008438c0','ShowLove','PCreatureLoving')):
    ed(r,'??0CCreatureAction_%s@@QAE@AAVCThingAICreature@@@Z'%n,(O,AI),('(*owner, -1.0f','((CThingCreatureBase&)owner, -1.0f'),('GetRandomAnimFromName(*owner,','GetRandomAnimFromName((CThingCreatureBase&)owner,'),(m+'(owner)',m+'((CThingCreatureBase*)&owner)'),('class CThingCreatureBase;','class CThingCreatureBase;\nclass CThingAICreature;   // derived from CThingCreatureBase'))
ed('00842370','??0CCreatureAction_AlertAllNearbyToThing@@QAE@AAVCThingAICreature@@JABVCThing@@@Z',
 ('    long m_thingToAlertTo;                  // +0xa8: the thing (UID word) the nearby creatures are alerted to\n    long m_alertRadius;                     // +0xac: the second argument word\n','    long Radius;                            // +0xa8 (Ego_r.pdb member names; PDB +0xb4 and +0xb8 sit 0xc high)\n    CThing* Thing;                          // +0xac\n'),
 ('('+O+', long thingToAlertTo, long alertRadius)','('+AI+', long radius, const CThing& thing)'),('(*owner, 0.0f','((CThingCreatureBase&)owner, 0.0f'),('*GetRandomLoadedAnimation(owner,','GetRandomAnimFromName((CThingCreatureBase&)owner,'),(B,G+B),
 (', m_thingToAlertTo(thingToAlertTo)',', Radius(radius)'),(', m_alertRadius(alertRadius)',', Thing((CThing*)&thing)'),('class CThingCreatureBase;','class CThingCreatureBase;\nclass CThing;\nclass CThingAICreature;   // derived from CThingCreatureBase'))
ed('00842960','??0CCreatureAction_PlayIntoLoopOutOfAnimation@@AAE@AAVCThingCreatureBase@@ABVCCharString@@_NJJ@Z',('    CCreatureAction_PlayIntoLoopOutOfAnimation('+O+',','private:\n    CCreatureAction_PlayIntoLoopOutOfAnimation('+R+','),('::CCreatureAction_PlayIntoLoopOutOfAnimation('+O,'::CCreatureAction_PlayIntoLoopOutOfAnimation('+R),(B,G+B),('(*owner, -1.0f, 1.0f, *GetAnimationEntry(owner,','(owner, -1.0f, 1.0f, GetRandomAnimFromName(owner,'))
ed('008440c0','??0CCreatureAction_PickUpThingAtTable@@QAE@AAVCThingCreatureBase@@AAVCThing@@ABVCCharString@@W4EMode@NCreatureMode@@@Z',
 (O+', CThing* thing, long kind, long tablePoint',R+', CThing& thing, const CCharString& animName, NCreatureMode::EMode mode'),('(*owner, -1.0f, 0.5f, *GetTableAnimation(owner, kind)','(owner, -1.0f, 0.5f, GetRandomAnimFromName(owner, animName)'),
 (B,G+B),('PThing(thing)','PThing(&thing)'),
 ('    long m_tablePoint;                      // +0xb0 (descriptive: the fourth argument)','    NCreatureMode::EMode Mode;              // +0xb0'),(', m_tablePoint(tablePoint)',', Mode(mode)'))

for r,n in (('00842370','GetRandomLoadedAnimation'),('00842960','GetAnimationEntry'),('008440c0','GetTableAnimation')):
    p=I+r+'.cpp'; t=open(p,errors='surrogateescape').read(); t,k=re.subn(r'(?m)^CAnimationEntry\* __fastcall '+n+r'\([^\n]*\n','',t); assert k==1,(r,k)
    if r=='008440c0': t=t.replace('class CThingCreatureBase;','#include "engine/NCreatureMode.h"   // EMode\nclass CThingCreatureBase;',1)
    if r!='00842370': t=t.replace('class CThingCreatureBase;','class CThingCreatureBase;\nclass CCharString;',1)
    open(p,'w',errors='surrogateescape').write(t)
