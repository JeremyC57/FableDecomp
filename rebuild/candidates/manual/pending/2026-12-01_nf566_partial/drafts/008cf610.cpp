// CCreatureAction_TentacleRise::FinishAction() -- remove creature mode 0x54 through the owner's mode manager, set the flag byte +0x10 of the owner's interface-9 component, base FinishAction, then make a CCreatureAction_TentacleIdle the owner's current action
// Leaf: ?FinishAction@CCreatureAction_TentacleRise@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CF610, length 231 bytes (+ int3 padding), plain `ret` (virtual). Vftable slot 4 of 0x01290304.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CVectorMap::LowerBound @ 0x0040F020 (inlined GetTC 0x31 = CTCCreatureModeManager,
//   then 9), CTCCreatureModeManager::RemoveMode(unsigned long) @ 0x0073ABA0, CCombatActionBase::FinishAction @ 0x00859A20,
//   CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030 (action code 50),
//   CThingCreatureBase::SetCurrentAction @ 0x006644F0, ~CCombatActionBase @ 0x0062E900.
// NF566 (2026-12-01; NF554-1 slot-named row, bin hdr_new_slot): onto engine/CCreatureAction_TentacleRise.h (VIRTUAL_MODEL, slot 4 public
//   virtual) over the MELEE CCombatActionBase (the landed 0x008C5370 WaspQueenDie prelude; FINISHACTION opt-in: the base call binds
//   ?FinishAction@CCombatActionBase@@MAEXXZ, 0x00859A20's self). Ego_r.pdb 0x00906970 / FableWin.pdb ?FinishAction@CCreatureAction_TentacleRise@@UAEXXZ.
//   Slot reading (NF563-2): Ego_r vftable 0x010A5F2C slot 4 is the same name; retail slots 3 (0x0062E9F0 PerformAction) and 5 (0x00692850
//   IsPlayingAnimation) are agree_pdb. Second check (NF542-2): Ego_r's twin makes the same calls in the same order.
//   CCreatureAction_TentacleIdle has no engine header (FableWin.pdb ??0CCreatureAction_TentacleIdle@@QAE@AAVCThingCreatureBase@@@Z, inline
//   here); the interface-9 component keeps HEAD's descriptive row-local view. Was the row-local ?FinishAction@CCreatureAction_TentacleRise@@QAEXXZ.
// Shape: the checked mode-manager lookup (component left in eax), then the UNCHECKED interface-9 lookup in an inline accessor.
#define FABLE_RETAIL_CCREATUREACTION_TENTACLERISE_VIRTUAL_MODEL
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

#include "engine/CCreatureAction_TentacleRise.h"

struct CTCInterface9 {                          // the owner's interface-9 component (descriptive, HEAD's view)
    unsigned char _pad[0x10];
    bool          m_flag10;                     // +0x10
};

class CCreatureAction_TentacleIdle : public CCombatActionBase { public:   // retail sizeof 0x114, vtable 0x01284DAC (no engine header)
    CCreatureAction_TentacleIdle(CThingCreatureBase& creature) : CCombatActionBase(creature, 50, CSoundPair()) { }
};

void CCreatureAction_TentacleRise::FinishAction()
{
    CTCCreatureModeManager* mode_manager;
    if (PCreature.Get()->GetTC(TCI_ENTITY_MODE_MANAGER, &mode_manager))
        mode_manager->RemoveMode(0x54);
    {
        CTCInterface9* component;
        PCreature.Get()->GetTC(TCI_TARGETED, &component);
        component->m_flag10 = true;
    }
    CCombatActionBase::FinishAction();
    PCreature.Get()->SetCurrentAction(CCreatureAction_TentacleIdle(*PCreature.Get()));
}
