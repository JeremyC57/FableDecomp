// CAIStateGroup_VersusEnemyBase::OnActivate() -- register the creature as a combatant against its target
// Leaf: ?OnActivate@CAIStateGroup_VersusEnemyBase@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00962A90, length 88 bytes (+ int3 padding).
// Callees: CThingCreatureBase::IsRegisteredCombatant() @ 0x00662410 (on PBrain->Creature: asks the
// world's combat manager; the manifest's "AddCombinationBlend" label is propagated),
// CBaseIntelligentPointer::GetPItem @ 0x00A01B50 three times on PTargetThing (+0x14, engine header
// CAIStateGroup_VersusEnemyBase.h): the inlined IS_THING_ALIVE (null, then dead bit +0x91 & 1)
// and the argument fetch, CAIStateGroupBase::GetPWorld @ 0x008FCFC0 (PBrain -> +0x1c -> +0x24),
// CCombatManager::RegisterCombatant(CThingCreatureBase*, CThingCreatureBase*, bool) @ 0x006EDC50
// on the world's combat manager at +0x4c.
// Shape: nothing happens when the creature is already registered; otherwise, with a live target,
// the creature (named local, ebx -- read before the GetPWorld call) and the target item are
// registered with `true`. The combat manager is a second named local (esi) so it is fetched before
// the right-to-left argument pushes (as a bare object expression it would be evaluated after them).
#include "fable_compiler.h"
#include "engine/CThing.h"

class CThingAICreature { public:
};

// Naming (NF480 gen, 2026-11-28): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / both PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x006EDC50 ?RegisterCombatant@CCombatManager@@QAEXAAVCThingCreatureBase@@0_N@Z (was ?RegisterCombatant@CCombatManager@@QAEXPAVCThingAICreature@@PAVCThing@@_N@Z)
class CThingCreatureBase;
class CCombatManager { public:
    void RegisterCombatant(CThingCreatureBase&, CThingCreatureBase&, bool);    // 0x006EDC50
};

class CWorld { public:
    unsigned char _pad[0x4c];
    CCombatManager* m_pCombatManager;           // +0x4c
};

struct CBaseIntelligentPointer {
    virtual void v00();
    void* m_pItem;                              // +0x04
    CThing* GetPItem();                         // 0x00A01B50
    FABLE_FORCEINLINE bool IsAlive()
    {
        if (GetPItem() != 0) {
            if (!GetPItem()->IsDead())
                return true;
        }
        return false;
    }
};

class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingAICreature* Creature;                 // +0x18
};

class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                           // +0x04
    long ScriptAIPriority;                      // +0x08
    void* Name_PStringData;                     // +0x0c
    unsigned char Terminated;                   // +0x10
    unsigned char Priority;                     // +0x11
    unsigned char Enabled;                      // +0x12
    unsigned char _pad_0x13;
protected:
    CWorld& GetWorld() const;                        // 0x008FCFC0 ?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ (Ego_r/FableWin, protected; agentNF16: was GetPWorld)
public:
};

struct CAIStateGroup_VersusEnemyBase : CAIStateGroupBase {
    CBaseIntelligentPointer PTargetThing;       // +0x14 CIntelligentPointer<CThingCreatureBase>
    virtual void OnActivate();
};

// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x00662410 ?IsInMeleeAsAttacker@CThingCreatureBase@@QBE_NXZ (was ?IsRegisteredCombatant@CThingAICreature@@QAE_NXZ)
class CThingCreatureBase { public: bool IsInMeleeAsAttacker() const; };
void CAIStateGroup_VersusEnemyBase::OnActivate()
{
    if (!reinterpret_cast<const CThingCreatureBase*>(PBrain->Creature)->IsInMeleeAsAttacker()) {
        if (PTargetThing.IsAlive()) {
            CThingAICreature* creature = PBrain->Creature;
            CCombatManager* combatManager = GetWorld().m_pCombatManager;
            combatManager->RegisterCombatant(*reinterpret_cast<CThingCreatureBase*>(creature), *reinterpret_cast<CThingCreatureBase*>(PTargetThing.GetPItem()), true);
        }
    }
}