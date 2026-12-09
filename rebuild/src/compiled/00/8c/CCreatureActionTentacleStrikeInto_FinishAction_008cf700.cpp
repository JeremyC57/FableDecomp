// CCreatureAction_TentacleStrikeInto::FinishAction() -- base FinishAction, add creature mode 0x53 through the owner's mode manager, queue the tentacle's strike damage, then make a CCreatureAction_TentacleStrikeLoop the owner's current action
// Leaf: ?FinishAction@CCreatureAction_TentacleStrikeInto@@UAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CF700, length 203 bytes (+ int3 padding), plain `ret` (virtual).
// Callees: CCombatActionBase::FinishAction @ 0x00859A20, CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CVectorMap::LowerBound
// @ 0x0040F020 (inlined GetInterface 0x31 = CTCCreatureModeManager), CTCCreatureModeManager::AddMode(unsigned long) @ 0x0073AE10,
// CTCKrakenTentacle::QueueStrikeDamage @ 0x007F1170, CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long,
// const CSoundPair&) @ 0x00858030 (action code 150), CThingCreatureBase::SetCurrentAction @ 0x006644F0, ~CCombatActionBase
// @ 0x0062E900.
// Shape: the checked mode-manager lookup (component in eax); the next action is a 0x120-byte temporary built in the
// SetCurrentAction call (as 0x008CF610 / landed 0x008C5370): base call, vtable 0x01284EF4, then the init-list members
// StartTick = -1, Interrupt = false, StartHealth = 0 through the zero register shared with the CSoundPair() temporary.
// Layout: Ego_r.pdb PTCTentacle +0x12c (retail +0x114); CCreatureAction_TentacleStrikeLoop StartTick / Interrupt /
// StartHealth at PDB +0x12c / +0x130 / +0x134, retail +0x114 / +0x118 / +0x11c (CCombatActionBase 0x114 in retail).
class CTCBase;
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CTCCreatureModeManager { public:
    bool AddMode(unsigned long mode);           // 0x0073AE10
};
class CTCKrakenTentacle { public:
    void QueueStrikeDamage();                   // 0x007F1170
};

class CSoundPair { public:
    long m_first;
    long m_second;
    CSoundPair() : m_first(0), m_second(0) { }
};

class CCombatActionBase;
// Naming (NF442 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x006644F0 ?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCreatureActionBase@@@Z (was ?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCombatActionBase@@@Z)
class CCreatureActionBase;
class CThingCreatureBase : public CThing { public:
    bool SetCurrentAction(CCreatureActionBase const&);   // 0x006644F0
};

class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"


class CCombatActionBase { public:
    virtual void v00();
    unsigned char _pad04[4];                    // +0x04
    CIntelligentPointer<CThingCreatureBase> PCreature;          // +0x08 CIntelligentPointer<CThingCreatureBase>
    unsigned char _pad10[0x114 - 0x10];         // +0x10
    // NF123 (2026-11-20, q6404): creature by reference, Ego_r.pdb ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@JABVCSoundPair@@@Z (0x00858030; was PAV).
    CCombatActionBase(CThingCreatureBase& owner, long actionCode, const CSoundPair& sound);   // 0x00858030
    virtual ~CCombatActionBase();                       // 0x0062E900
protected:
    virtual void FinishAction();                // 0x00859A20 ?FinishAction@CCombatActionBase@@MAEXXZ (Ego_r.pdb + FableWin.pdb: protected virtual)
public:
};

class CCreatureAction_TentacleStrikeLoop : public CCombatActionBase { public:   // vtable 0x01284EF4
    long  StartTick;                            // +0x114
    bool  Interrupt;                            // +0x118
    float StartHealth;                          // +0x11c
    virtual void v00();
    CCreatureAction_TentacleStrikeLoop(CThingCreatureBase* owner)
        : CCombatActionBase(*owner, 150, CSoundPair()), StartTick(-1), Interrupt(false), StartHealth(0) { }
};

class CCreatureAction_TentacleStrikeInto : public CCombatActionBase { public:
    CTCKrakenTentacle* PTCTentacle;             // +0x114 (PDB +0x12c)
    virtual void FinishAction();                // ?FinishAction@CCreatureAction_TentacleStrikeInto@@UAEXXZ (Ego_r.pdb + FableWin.pdb: public virtual)
};

void CCreatureAction_TentacleStrikeInto::FinishAction()
{
    CCombatActionBase::FinishAction();
    CTCCreatureModeManager* modeManager;
    if (PCreature.Get()->GetTC(TCI_ENTITY_MODE_MANAGER, &modeManager))
        modeManager->AddMode(0x53);
    PTCTentacle->QueueStrikeDamage();
    PCreature.Get()->SetCurrentAction(*reinterpret_cast<CCreatureActionBase const*>(&(CCreatureAction_TentacleStrikeLoop(PCreature.Get()))));
}