// Leaf: ?FinishAction@CCreatureAction_UnsheatheToShowToSheatheTrophy@@UAEXXZ
// Naming (NF449 gen, 2026-11-25): callee-only respell of this row's base / member construct calls to the PDB constructor spelling
//   (T1 tracker; target self rows' Leaf): the row's own bodiless model ctor takes the PDB parameter types, call sites pass *x:
//   0x006DF730 ??0CCreatureAction_ShowTrophy@@QAE@AAVCThingCreatureBase@@AAVCThing@@ABVCCharString@@J@Z (was ??0CCreatureAction_ShowTrophy@@QAE@PAVCThing@@0ABVCCharString@@J@Z)
// CCreatureAction_UnsheatheToShowToSheatheTrophy::FinishAction() -- base (unsheathe) FinishAction, then hand the creature a temporary CCreatureAction_ShowToSheatheTrophy(creature, Trophy, ShowAnimName) as its current action
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006DD8F0, length 132 bytes.
// Callees: CCreatureAction_UnsheatheItemFromInventory::FinishAction @ 0x0069FC40 (direct base call), CBaseIntelligentPointer::
// GetPItem @ 0x00A01B50 (PCreature at +8 twice, Trophy at +0xbc), CCreatureAction_ShowTrophy::CCreatureAction_ShowTrophy(
// CThingCreatureBase*, CThing*, const CCharString&, long) @ 0x006DF730, CThingCreatureBase::SetCurrentAction @ 0x006644F0,
// CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10 (twice), CCreatureActionBase::~CCreatureActionBase @ 0x00693EF0
// (manifest "CPhysicsMeshInfo::~CPhysicsMeshInfo" is propagated).
// Shape: the creature is fetched into a named local BEFORE the trophy (VC would otherwise evaluate the right-hand argument
// first); the 0xc0-byte temporary's inline constructor adds the ShowToSheatheTrophy vtable 0x0125F9F4 after the
// out-of-line ShowTrophy constructor (action code 1001); its implicit destructor destroys PEmitter (+0xb5, packed after the
// PostedDeed byte) and PTrophyBeingShown (+0xa8) through the out-of-line CBaseIntelligentPointer destructor, then the base.
// Retail layouts are 0xc below Ego_r.pdb (CCreatureActionBase 0xa8): ShowAnimName +0xb8, Trophy +0xbc; modelled locally.
// Name fix (agentNF6 2026-11-10): CThingCreatureBase::SetCurrentAction 0x006644F0 is ?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCreatureActionBase@@@Z (Ego_r.pdb / FableWin.pdb): a CThingCreatureBase member, bool, the action by const reference.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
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
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_SHOWTROPHY_USE
#define FABLE_RETAIL_VT_CCREATUREACTION_SHOWTROPHY
#define FABLE_RETAIL_SHOWTROPHY_IMPLICIT_DTOR_PASS33
#define FABLE_RETAIL_CCREATUREACTION_SHOWTOSHEATHETROPHY_INLINE_CTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_UnsheatheToShowToSheatheTrophy.h"
#include "engine/CCreatureAction_ShowToSheatheTrophy.h"
void CCreatureAction_UnsheatheToShowToSheatheTrophy::FinishAction()
{
    CCreatureAction_UnsheatheItemFromInventory::FinishAction();
    CThingCreatureBase* creature = PCreature.Get();
    PCreature->SetCurrentAction(CCreatureAction_ShowToSheatheTrophy(*creature, *Trophy.Get(), ShowAnimName));
}
