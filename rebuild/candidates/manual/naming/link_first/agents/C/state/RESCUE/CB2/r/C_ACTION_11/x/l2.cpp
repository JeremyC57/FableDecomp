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
// Class (account C, 2026-12-25): the shared headers in place of the local copies of the action classes; the class table has retail's whole list.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CCREATUREACTION_TENTACLESTRIKELOOP_INLINE_CTOR
#define FABLE_RETAIL_CCREATUREACTION_TENTACLESTRIKEINTO_INLINE_CTOR
#define FABLE_RETAIL_CCREATUREACTION_TENTACLESTRIKEINTO_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_TENTACLESTRIKEINTO_CONSTRUCTORS
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/CTCCreatureModeManager.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
class CThing; class CThingCreatureBase;
class CCreatureAction_TentacleStrikeLoop : public CCombatActionBase {
public:
#ifdef FABLE_RETAIL_CCREATUREACTION_TENTACLESTRIKELOOP_INLINE_CTOR
    CCreatureAction_TentacleStrikeLoop(CThingCreatureBase& creature, long start_tick = -1) : CCombatActionBase(creature, 150, CSoundPair()), StartTick(start_tick), Interrupt(false) { StartHealth = 0.0f; }
#else
    CCreatureAction_TentacleStrikeLoop(CThingCreatureBase& creature, long start_tick = -1);   // 0x008CF990
#endif
    virtual CCreatureActionBase* Clone() const;                          // slot 11 0x008CFB70
    virtual void Initialise();                                           // slot 12 0x008CF370
    virtual void FrameUpdate();                                          // slot 56 0x008CF460
    virtual void FinishAction();                                         // slot 4 0x008CF7D0
    virtual bool IsUsingAnimationMovement() const;                       // slot 57 0x008CF9E0
    virtual bool IsMovementUsingPhysics() const;                         // slot 59 0x008CF9F0
private:
    long StartTick;                                             // +0x114
    bool Interrupt;                                             // +0x118
    float StartHealth;                                          // +0x11c
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_TentacleStrikeLoop) == 0x120);
#include "engine/CCreatureAction_TentacleStrikeInto.h"

class CTCKrakenTentacle { public:
    void QueueStrikeDamage();                   // 0x007F1170
};

void CCreatureAction_TentacleStrikeInto::FinishAction()
{
    CCombatActionBase::FinishAction();
    CTCCreatureModeManager* modeManager;
    if (PCreature.Get()->GetTC(TCI_ENTITY_MODE_MANAGER, &modeManager))
        modeManager->AddMode(0x53);
    PTCTentacle->QueueStrikeDamage();
    PCreature.Get()->SetCurrentAction(CCreatureAction_TentacleStrikeLoop(*PCreature.Get()));
}
