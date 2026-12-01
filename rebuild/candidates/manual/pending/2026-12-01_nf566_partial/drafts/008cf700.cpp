// CCreatureAction_TentacleStrikeInto::FinishAction() -- base FinishAction, add creature mode 0x53 through the owner's mode manager, queue the tentacle's strike damage, then make a CCreatureAction_TentacleStrikeLoop the owner's current action
// Leaf: ?FinishAction@CCreatureAction_TentacleStrikeInto@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CF700, length 203 bytes (+ int3 padding), plain `ret` (virtual). Vftable slot 4 of 0x0129044C.
// Callees: CCombatActionBase::FinishAction @ 0x00859A20, CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CVectorMap::LowerBound
//   @ 0x0040F020 (inlined GetTC 0x31 = CTCCreatureModeManager), CTCCreatureModeManager::AddMode(unsigned long) @ 0x0073AE10,
//   CTCKrakenTentacle::QueueStrikeDamage @ 0x007F1170, CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&)
//   @ 0x00858030 (action code 150), CThingCreatureBase::SetCurrentAction @ 0x006644F0, ~CCombatActionBase @ 0x0062E900.
// NF566 (2026-12-01; NF554-1 slot-named row, bin hdr_new_slot): onto engine/CCreatureAction_TentacleStrikeInto.h (VIRTUAL_MODEL, slot 4
//   public virtual; PTCTentacle +0x114) over the MELEE CCombatActionBase (the landed 0x008C5370 WaspQueenDie prelude) (FINISHACTION opt-in: the base call binds
//   ?FinishAction@CCombatActionBase@@MAEXXZ, 0x00859A20's self). Ego_r.pdb 0x00906A80 / FableWin.pdb
//   ?FinishAction@CCreatureAction_TentacleStrikeInto@@UAEXXZ. Slot reading (NF563-2): Ego_r vftable 0x010A6074 slot 4 is the same name;
//   retail slots 3 (0x0062E9F0 PerformAction) and 5 (0x00692850 IsPlayingAnimation) are agree_pdb. Second check (NF542-2): Ego_r's twin
//   makes the same calls in the same order. CCreatureAction_TentacleStrikeLoop has no engine header: HEAD's row-local model stays.
//   Was the row-local ?FinishAction@CCreatureAction_TentacleStrikeInto@@QAEXXZ.
#define FABLE_RETAIL_CCREATUREACTION_TENTACLESTRIKEINTO_VIRTUAL_MODEL
#define FABLE_RETAIL_CCOMBATACTIONBASE_ALLOWSCOMBINATIONANIMS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_ACCESSORS
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CCombatActionBase.h"
#include "engine/CTCCreatureModeManager.h"

#include "engine/CCreatureAction_TentacleStrikeInto.h"

class CTCKrakenTentacle { public:
    void QueueStrikeDamage();                   // 0x007F1170
};

class CCreatureAction_TentacleStrikeLoop : public CCombatActionBase { public:   // retail sizeof 0x120, vtable 0x01284EF4 (no engine header)
    CCreatureAction_TentacleStrikeLoop(CThingCreatureBase& creature)
        : CCombatActionBase(creature, 150, CSoundPair()), StartTick(-1), Interrupt(false), StartHealth(0) { }
protected:
    long  StartTick;                            // +0x114
    bool  Interrupt;                            // +0x118
    float StartHealth;                          // +0x11c
};

void CCreatureAction_TentacleStrikeInto::FinishAction()
{
    CCombatActionBase::FinishAction();
    CTCCreatureModeManager* mode_manager;
    if (PCreature.Get()->GetTC(TCI_ENTITY_MODE_MANAGER, &mode_manager))
        mode_manager->AddMode(0x53);
    PTCTentacle->QueueStrikeDamage();
    PCreature.Get()->SetCurrentAction(CCreatureAction_TentacleStrikeLoop(*PCreature.Get()));
}
