// CAIStateGroup_EnemyCreatureBase::Initialise(CAIBrain&, CThingAICreature&, long, EScriptAIPriority, const CCharString&)
// Leaf: ?Initialise@CAIStateGroup_EnemyCreatureBase@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z
// Naming (NF540, 2026-11-30; NF533-1, R489-3): Ego_r.pdb / FableWin.pdb ?Initialise@CAIStateGroup_EnemyCreatureBase@@UAEXAAVCAIBrain@@
//   AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z, the spelling the landed 0x0095A380 binds here; engine/
//   CAIStateGroup_EnemyCreatureBase.h declares it so. The script priority is the EScriptAIPriority enum from engine/EScriptAIPriority.h
//   (was `typedef long`); the base call binds ?Initialise@CAIStateGroupBase@@UAEX...JW4EScriptAIPriority@@... 0x008FCEC0 (table line,
//   witness 0x009580D0). The other binder 0x0095A890 is respelled in the same unit. Was ...JJABVCCharString@@@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0091D820, length 44 bytes (+ int3 padding).
// Callees: CAIStateGroupBase::Initialise @ 0x008FCEC0 (five arguments forwarded), then the
// class's own virtual at slot 14 (+0x38) on `this` -- the leaf initialiser hook that the
// EnemyCreatureBase family adds below CAIStateGroupBase's 14 slots (sibling of CleanupLeaf at
// slot 17); named InitialiseLeaf here. The base is modelled with the 14 retail slots so the
// hook lands at +0x38.
class CAIBrain;
class CThingAICreature;
class CCharString;
#define FABLE_RETAIL_PHASE1_GUARD_PASS29
#include "engine/EScriptAIPriority.h"

class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    virtual void Initialise(CAIBrain& brain, CThingAICreature& creature, long priority, EScriptAIPriority scriptPriority, const CCharString& name);   // 0x008FCEC0
    virtual void OnActivate();
    virtual void InitCreaturePosition();
    virtual bool AllowPriorityOverlap();
    virtual bool IsStillValid();
    virtual const char* GetDebugText();
    virtual bool IsTimingCritical();
    virtual long GetStateGroupType();
    virtual void Cleanup();
    virtual void OnReplace();
    virtual bool IsRunnable();
    virtual void Update();
    virtual void InitStateGroup(CAIBrain& brain, CThingAICreature& creature);
    unsigned char _pad[0x10];               // +0x4..+0x13
};

struct CAIStateGroup_EnemyCreatureBase : CAIStateGroupBase {
    unsigned char PTargetThing[8];          // +0x14 CIntelligentPointer<CThingCreatureBase>
    virtual void Initialise(CAIBrain& brain, CThingAICreature& creature, long priority, EScriptAIPriority scriptPriority, const CCharString& name);
    virtual void InitialiseLeaf();          // slot 14 (+0x38)
};

void CAIStateGroup_EnemyCreatureBase::Initialise(CAIBrain& brain, CThingAICreature& creature, long priority, EScriptAIPriority scriptPriority, const CCharString& name)
{
    CAIStateGroupBase::Initialise(brain, creature, priority, scriptPriority, name);
    InitialiseLeaf();
}