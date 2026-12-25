// CCreatureAction_TentacleRise::FinishAction() -- remove creature mode 0x54 through the owner's mode manager, set the flag byte +0x10 of the owner's interface-9 component, base FinishAction, then make a CCreatureAction_TentacleIdle the owner's current action
// Leaf: ?FinishAction@CCreatureAction_TentacleRise@@UAEXXZ
// Naming (NF457, r454b unit with 0x008CF920): the in-class CCreatureAction_TentacleIdle constructor takes `CThingCreatureBase&`, ??0CCreatureAction_TentacleIdle@@QAE@AAVCThingCreatureBase@@@Z as FableWin.pdb spells it (the out-of-line row 0x008CF920); it stays inline here (retail expands it), so the object is unchanged.
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CF610, length 231 bytes (+ int3 padding), plain `ret` (virtual).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface 0x31 =
// CTCCreatureModeManager, then 9), CTCCreatureModeManager::RemoveMode(unsigned long) @ 0x0073ABA0, CCombatActionBase::FinishAction
// @ 0x00859A20, CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030 (action code 50),
// CThingCreatureBase::SetCurrentAction @ 0x006644F0, ~CCombatActionBase @ 0x0062E900 (manifest "~CTCLightningOrb" is propagated).
// Shape: the checked mode-manager lookup (component left in eax), then the UNCHECKED interface-9 lookup in an inline accessor
// (absent arm reads the shared key word); the idle action is a 0x114-byte temporary built in the SetCurrentAction call (the
// landed CCreatureAction_WaspQueenDie::FinishAction 0x008C5370 shape): its inline constructor stores the vtable 0x01284DAC
// after the base call, the CSoundPair() temporary is zeroed through ecx after the first two pushes, and the owner for the
// call's `this` is fetched after the temporary is built.
// Layout: owner CIntelligentPointer +8.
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
#define FABLE_RETAIL_CTCTARGETED
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CCREATUREACTION_TENTACLEIDLE_INLINE_CTOR
#define FABLE_RETAIL_CCREATUREACTION_TENTACLERISE_INLINE_CTOR
#define FABLE_RETAIL_CCREATUREACTION_TENTACLERISE_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_TENTACLERISE_CONSTRUCTORS
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/CTCTargeted.h"
#include "engine/CTCCreatureModeManager.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_TentacleIdle.h"
#include "engine/CCreatureAction_TentacleRise.h"

static FABLE_FORCEINLINE CTCTargeted* GetTargeted(const CIntelligentPointer<CThingCreatureBase>& creature)   // Fidelity: scaffolding, not retail; the unchecked lookup as one expression, as in the landed FrameUpdate 0x008CF460
{
    CTCTargeted* component;
    creature.Get()->GetTC(TCI_TARGETED, &component);
    return component;
}

void CCreatureAction_TentacleRise::FinishAction()
{
    CTCCreatureModeManager* modeManager;
    if (PCreature.Get()->GetTC(TCI_ENTITY_MODE_MANAGER, &modeManager))
        modeManager->RemoveMode(0x54);
    GetTargeted(PCreature)->SetTargetable(true);
    CCombatActionBase::FinishAction();
    PCreature.Get()->SetCurrentAction(CCreatureAction_TentacleIdle(*PCreature.Get()));
}
