# C_ACTION_2: Bandit King stuck / unstuck; headers = HEAD text (hand/) or C_ACTION_1's inc text (inc/) + own switches
import glob,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; B=S+'lanes/CB2/r/C_ACTION_2/'; A=S+'lanes/CB2/r/C_ACTION_1/'; W=S+'wt_cb2_h/rebuild/'
rd=lambda p:open(p,encoding='latin-1',newline='').read()
def one(t,a,b): assert t.count(a)==1,(t.count(a),a); return t.replace(a,b)
UC='''#ifdef FABLE_RETAIL_CCREATUREACTION_BANDITKINGUNSTUCK_CREATURE_CTOR_INLINE    // off by default (account C, 2026-12-25); needs FABLE_RETAIL_VT_CCREATUREACTION_BANDITKINGUNSTUCK, which declares it
// 0x008C9620 ??0CCreatureAction_BanditKingUnstuck@@QAE@AAVCThingCreatureBase@@@Z (FableWin.pdb): inline, because 0x008C8C30, 0x008C8F70 and 0x008C91E0 have it expanded and nothing calls 0x008C9620
inline CCreatureAction_BanditKingUnstuck::CCreatureAction_BanditKingUnstuck(CThingCreatureBase& creature)
    : CCombatActionBase(creature, 150, CSoundPair())
    , NoTarget(true)
{
}
#endif
'''
SC='''public:
#ifdef FABLE_RETAIL_CCREATUREACTION_BANDITKINGSTUCK_POINTER_MEMBERS    // off by default (account C, 2026-12-25): the two pointers with the type of the PDBs
#ifndef FABLE_RETAIL_VT_CCREATUREACTION_BANDITKINGSTUCK
    CCreatureAction_BanditKingStuck(CThingCreatureBase& creature, CThing& target, long timesToLoop, CThing* pObstruction, CThing* pStuckEffect);   // 0x008C94D0 ??0CCreatureAction_BanditKingStuck@@QAE@AAVCThingCreatureBase@@AAVCThing@@JPAV2@2@Z (Ego_r.pdb, FableWin.pdb)
#endif
    long          TimesToLoop;                               // +0x114
    CIntelligentPointer<CThing> PStuckEffect;                // +0x118
    CIntelligentPointer<CThing> PObstruction;                // +0x120
#else
'''
def natural(x):
    N='FABLE_RETAIL_CCREATUREACTION_BANDITKINGUNSTUCK_NATURAL'; i=x.index('#ifdef FABLE_RETAIL_CCREATUREACTION_BANDITKINGUNSTUCK_VIRTUAL_MODEL'); p='#pragma pack(push, 1)\n'; j=x.index(p,i)+len(p)
    x=x[:j]+'#ifdef '+N+'    // off by default (account C, 2026-12-25): natural alignment, no named tail bytes; Clone 0x008C98E0 copies the two members only\n#pragma pack(4)\n#endif\n'+x[j:]
    k=x.index('    unsigned char _pad_0x116[0x2];',j); e=x.index('\n',k)+1; x=x[:k]+'#ifndef '+N+'\n'+x[k:e]+'#endif\n'+x[e:]
    a='FABLE_STATIC_ASSERT(offsetof(CCreatureAction_BanditKingUnstuck, _pad_0x116) == 0x116);\n'; return one(x,a,'#ifndef '+N+'\n'+a+'#endif\n')
for d,src in (('hand',W+'include/engine/'),('inc',A+'inc/engine/')):
    for h in glob.glob(src+'*.h') if d=='inc' else []: open(B+'inc/engine/'+os.path.basename(h),'w',encoding='latin-1',newline='').write(rd(h))
    p=src+'CCreatureAction_BanditKingUnstuck.h'; t=rd(p)
    if 'NATURAL' not in t: t=natural(t)
    m='#pragma pack(pop)\n'; k=t.index(m,t.index('_VIRTUAL_MODEL'))+len(m); t=t[:k]+UC+t[k:]; open(B+d+'/engine/CCreatureAction_BanditKingUnstuck.h','w',encoding='latin-1',newline='').write(t)
    p=src+'CCreatureAction_BanditKingStuck.h'; t=rd(p if os.path.exists(p) else W+'include/engine/CCreatureAction_BanditKingStuck.h')
    i=t.index('#else\n#pragma pack(push, 1)'); a,b=t[:i],t[i:]
    m='public:\n    long          TimesToLoop;'; a=one(a,m,SC+m.split('\n')[1]); m='    unsigned char PObstruction[0x8];'; k=a.index(m); e=a.index('\n',k)+1; a=a[:e]+'#endif\n'+a[e:]
    open(B+d+'/engine/CCreatureAction_BanditKingStuck.h','w',encoding='latin-1',newline='').write(a+b)
SW='CCHARSTRING BASE_OBJECT DEF_CLASS_BASE CTHING CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CINTELLIGENTPOINTER CCOUNTEDPOINTER C3DVECTOR CCREATUREACTIONBASE CCREATUREACTIONBASE_FULL_MEMBERS KRAKEN_ROAR'.split()
INC='#include "fable_string.h"\n#include "stlport/fable_containers.h"\n#include "engine/CThingCreatureBase.h"\n#include "engine/CCreatureActionBase.h"\n#include "engine/CCombatActionBase.h"\n'
CL='// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail\'s 81 slots.\n'
U='CCREATUREACTION_BANDITKINGUNSTUCK'; K='CCREATUREACTION_BANDITKINGSTUCK'
US=[U+'_VIRTUAL_MODEL',U+'_NATURAL',U+'_CREATURE_CTOR_INLINE','VT_'+U,'VT_CCOMBATACTIONBASE','CCOMBATACTIONBASE_SOUNDCTOR','CCOMBATACTIONBASE_TARGETCTOR']; KS=[K+'_VIRTUAL_MODEL',K+'_POINTER_MEMBERS']+(['VT_'+K] if '#ifdef FABLE_RETAIL_VT_'+K in rd(B+'inc/engine/CCreatureAction_BanditKingStuck.h') else [])
def head(a,n,cut): # comment head of the landed row
    t=rd(glob.glob(W+'src/compiled/00/8c/*_%s.cpp'%a)[0]); return t[:t.index(cut)]
def row(a,leaf,cut,sw,inc,body,fix=()):
    h=head(a,0,cut).split('\n'); h=[l for l in h if not l.startswith('// Leaf:')]; h.insert(1,'// Leaf: '+leaf); h='\n'.join(h)
    for x,y in fix: h=one(h,x,y)
    open(B+'e/%s.cpp'%a,'w',encoding='latin-1',newline='').write(h+CL+''.join('#define FABLE_RETAIL_%s\n'%s for s in SW+sw)+INC+''.join('#include "engine/%s.h"\n'%i for i in inc)+body)
UH='CCreatureAction_BanditKingUnstuck'; KH='CCreatureAction_BanditKingStuck'
row('008c94d0','??0CCreatureAction_BanditKingStuck@@QAE@AAVCThingCreatureBase@@AAVCThing@@JPAV2@2@Z','class CThingCreatureBase;',KS+US[4:],[KH],'''CCreatureAction_BanditKingStuck::CCreatureAction_BanditKingStuck(CThingCreatureBase& creature, CThing& target, long timesToLoop, CThing* pObstruction, CThing* pStuckEffect)
    : CCombatActionBase(creature, target, 150, CSoundPair())
    , TimesToLoop(timesToLoop)
    , PStuckEffect(pStuckEffect)
    , PObstruction(pObstruction)
{
}
''')
row('008c95b0','??0CCreatureAction_BanditKingUnstuck@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z','class CThingCreatureBase;',US,[UH],'''CCreatureAction_BanditKingUnstuck::CCreatureAction_BanditKingUnstuck(CThingCreatureBase& creature, CThing& target)
    : CCombatActionBase(creature, target, 150, CSoundPair())
    , NoTarget(false)
{
}
''')
row('008c9620','??0CCreatureAction_BanditKingUnstuck@@QAE@AAVCThingCreatureBase@@@Z','class CThingCreatureBase;',US,[UH],'''namespace {
#pragma inline_depth(0)
void* ReferenceConstructor(CThingCreatureBase& creature) { return new CCreatureAction_BanditKingUnstuck(creature); }   // the constructor is inline in the class: this makes the compiler write its copy
#pragma inline_depth()
}
''')
AL='''inline bool IS_THING_ALIVE(const CIntelligentPointer<CThing>& p)
{
    if (p.GetPItem() != 0) {
        if (!p->IsDead())
            return true;
    }
    return false;
}

'''
t=rd(glob.glob(W+'src/compiled/00/8c/*_008c8f70.cpp')[0]); b=t[t.index('void CCreatureAction_BanditKingStuck::FinishAction()'):]
b=b.replace('*reinterpret_cast<CCreatureActionBase const*>(&(CCreatureAction_BanditKingUnstuck(creature, ((CThing*)PTarget.GetPItem()))))','CCreatureAction_BanditKingUnstuck(*creature, *((CThing*)PTarget.GetPItem()))').replace('*reinterpret_cast<CCreatureActionBase const*>(&(CCreatureAction_BanditKingStuck(creature, target, TimesToLoop - 1, obstruction, ((CThing*)PStuckEffect.GetPItem()))))','CCreatureAction_BanditKingStuck(*creature, *target, TimesToLoop - 1, obstruction, ((CThing*)PStuckEffect.GetPItem()))').replace('*reinterpret_cast<CCreatureActionBase const*>(&(CCreatureAction_BanditKingUnstuck(PCreature.GetPItem())))','CCreatureAction_BanditKingUnstuck(*PCreature.GetPItem())').replace('CIntelligentPointer none','CIntelligentPointer<CThing> none')
assert 'reinterpret' not in b,b
open(B+'body8f70.txt','w').write(b)
row('008c8f70','?FinishAction@CCreatureAction_BanditKingStuck@@UAEXXZ','#include "engine/CThing.h"',KS+US+['CINTELLIGENTPOINTER_ASSIGN'],[KH,UH],AL+(rd(B+'hand8f70.txt') if os.path.exists(B+'hand8f70.txt') else b))
GH='CCreatureAction_BanditKingStuckGetHit'
open(B+'inc/engine/%s.h'%GH,'w').write('''#ifndef FABLE_ENGINE_CCREATUREACTION_BANDITKINGSTUCKGETHIT_H
#define FABLE_ENGINE_CCREATUREACTION_BANDITKINGSTUCKGETHIT_H
// CCreatureAction_BanditKingStuckGetHit (account C, 2026-12-25): the whole class for the rows that define its functions or emit its table.
// Table 0x01281EE4, 81 slots: slot 0 the deleting destructor, FinishAction 4, Clone 11 and Initialise 12; the other slots are the base's.
// Names and order: FableWin.pdb class record; the names also in Ego_r.pdb. RTTI: CCreatureAction_BanditKingStuckGetHit : CCombatActionBase. Layout: PStuckEffect of Ego_r.pdb behind the base (0x114).
#ifndef FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE                                 // the base with its whole list of virtual functions
#endif
#include "engine/CCombatActionBase.h"
#include "engine/CIntelligentPointer.h"
class CThing;
class CCreatureAction_BanditKingStuckGetHit : public CCombatActionBase {
public:
    CCreatureAction_BanditKingStuckGetHit();                              // 0x008C91B0
    virtual CCreatureActionBase* Clone() const;    // slot 11, 0x008C9930
    virtual void Initialise();    // slot 12, 0x008C87A0
    virtual void FinishAction();    // slot 4, 0x008C91E0
    CIntelligentPointer<CThing> PStuckEffect;    // +0x114
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_BanditKingStuckGetHit) == 0x11c);
#endif
''')
row('008c91e0','?FinishAction@CCreatureAction_BanditKingStuckGetHit@@UAEXXZ','#include "engine/CThing.h"',US+['CINTELLIGENTPOINTER_ASSIGN'],[GH,UH],AL+'''void CCreatureAction_BanditKingStuckGetHit::FinishAction()
{
    CCombatActionBase::FinishAction();
    PCreature->SetCurrentAction(CCreatureAction_BanditKingUnstuck(*PCreature.Get()));
    if (IS_THING_ALIVE(PStuckEffect)) {
        PStuckEffect->Kill(true);
        PStuckEffect = 0;
    }
}
''')
row('008c91b0','??0CCreatureAction_BanditKingStuckGetHit@@QAE@XZ','class CBaseObject;',['VT_CCOMBATACTIONBASE','CCOMBATACTIONBASE_PRIORITYCTOR'],[GH],'''CCreatureAction_BanditKingStuckGetHit::CCreatureAction_BanditKingStuckGetHit()
    : CCombatActionBase(250)
{
}
''')
LU='CCREATUREACTION_BANDITKINGLUNGE'
row('008c8c30','?FinishAction@CCreatureAction_BanditKingLunge@@UAEXXZ','class CTCBase;',KS+US+[LU+'_VIRTUAL_MODEL','CTHING_GETTC_EXPANDED','CHITLOCATION_SETENABLED','CTCDPHYSICALOBSTRUCTION_CREATE','CTCBASE','CTCPHYSICSBASE','CTCCREATUREMODEMANAGER','CTCHITLOCATIONS_WITHDEFNAME'],[],'''#include "engine/C3DVector.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/NHitLocations_CHitLocation.h"
#include "engine/CTCHitLocations.h"
#include "engine/CTCBoss.h"
#include "engine/CTCDPhysicalObstruction.h"
#include "engine/CCreatureAction_BanditKingLunge.h"
#include "engine/CCreatureAction_BanditKingStuck.h"
#include "engine/CCreatureAction_BanditKingUnstuck.h"
'''+AL+'''void CCreatureAction_BanditKingLunge::FinishAction()
{
    CCombatActionBase::FinishAction();
    if (IS_THING_ALIVE(PTarget) && FramesRunning >= TotalTime) {
        CTCCreatureModeManager* modeManager;
        PCreature->GetTC(TCI_ENTITY_MODE_MANAGER, &modeManager);
        modeManager->AddMode(0x53);
        CTCHitLocations* hitLocations;
        PCreature->GetTC(TCI_HIT_LOCATIONS, &hitLocations);
        NHitLocations::CHitLocation* stuck = hitLocations->GetPHitLocationWithDefName("HIT_LOCATION_TWINBLADE_STUCK");
        NHitLocations::CHitLocation* normal = hitLocations->GetPHitLocationWithDefName("HIT_LOCATION_TWINBLADE");
        if (stuck)
            stuck->SetEnabled(true);
        if (normal)
            normal->SetEnabled(false);
        long stuckLoops = 0;
        CTCBoss* boss;
        if (PCreature->GetTC(TCI_BOSS, &boss))
            stuckLoops = boss->GetBossDef().TwinBladeStuckLoops;
        C3DVector position = PCreature->GetPos();
        position += PCreature->GetPhysicsTC()->GetFacingVector() * 0.5f;
        CThing* obstruction = CTCDPhysicalObstruction::Create(position, position, 1.5f);
        if (obstruction && !obstruction->IsDead()) {
            CTCDPhysicalObstruction* physicalObstruction;
            obstruction->GetTC(TCI_PHYSICAL_OBSTRUCTION, &physicalObstruction);
            physicalObstruction->SetThingToIgnoreObstruction(PCreature.Get());
        }
        CThing* target = PTarget.Get();
        CThingCreatureBase* owner = PCreature.Get();
        CThingCreatureBase* self = PCreature.Get();
        bool refused = !self->SetCurrentAction(CCreatureAction_BanditKingStuck(*owner, *target, stuckLoops, obstruction, 0));
        if (refused && obstruction && !obstruction->IsDead())
            obstruction->Kill(true);
    }
    else {
        PCreature->SetCurrentAction(CCreatureAction_BanditKingUnstuck(*PCreature.Get()));
    }
}
''')
