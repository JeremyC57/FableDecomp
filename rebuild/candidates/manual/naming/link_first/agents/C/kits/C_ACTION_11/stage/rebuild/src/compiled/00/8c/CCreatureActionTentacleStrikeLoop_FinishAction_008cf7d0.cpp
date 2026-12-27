// CCreatureAction_TentacleStrikeLoop::FinishAction() -- base FinishAction; keep looping (a new TentacleStrikeLoop with the same start tick) until interrupted or the tentacle def's smack-down time has elapsed, then switch to TentacleStrikeOutOf
// Leaf: ?FinishAction@CCreatureAction_TentacleStrikeLoop@@UAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x008CF7D0, 287 bytes, virtual FinishAction (slot 4), plain `ret`.
// Callees: CCombatActionBase::FinishAction 0x00859A20 (direct, first), CBaseIntelligentPointer::GetPItem 0x00A01B50,
//   CVectorMap::LowerBound 0x0040F020 (the unchecked GetInterface 0xE3 = CTCKrakenTentacle, bit 3 of +0x3c), CWorld::GetFrame
//   0x0049D870 (static __fastcall), _ftol2 0x00BFEA70, CCreatureAction_TentacleStrikeLoop(CThingCreatureBase&, long) 0x008CF990,
//   CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) 0x00858030 (the inline TentacleStrikeOutOf ctor, action 250,
//   vtable 0x0128503C), CThingCreatureBase::SetCurrentAction 0x006644F0, ~CCombatActionBase 0x0062E900.
//   Global: CMainGameComponent::ConstantFPS 0x01375550 (protected static long, read through the inline GetConstantFPS()).
// Layout: Ego_r.pdb CTCKrakenTentacle::PTentacleDef +0x0c (CDefPointer<const CKrakenTentacleDef>), CKrakenTentacleDef::
//   TentacleSmackDownTime +0x28; StartTick / Interrupt / StartHealth retail +0x114 / +0x118 / +0x11c (PDB +0x12c / +0x130 / +0x134).
// Shape: the tentacle comes from the unchecked out-parameter lookup in an inline accessor (as the landed FrameUpdate 0x008CF460);
//   the limit is written `(long)(def->TentacleSmackDownTime * GetConstantFPS())`: the fps-first spelling keeps the int-to-float
//   spill in its own slot and costs the frame 4 bytes (the lookup key no longer packs with the CSoundPair temporary).
// Naming (NF459, r454b unit with 0x008CFA10): the CCreatureAction_TentacleStrikeOutOf constructor takes `CThingCreatureBase&` (PDB spelling ??0CCreatureAction_TentacleStrikeOutOf@@QAE@AAVCThingCreatureBase@@@Z); the construction passes `*p` for `p`, the same pointer, so the object is unchanged but for the callee name.
// Naming (NF459, r454b unit with 0x008CF990): the CCreatureAction_TentacleStrikeLoop constructor takes `CThingCreatureBase&` (PDB spelling ??0CCreatureAction_TentacleStrikeLoop@@QAE@AAVCThingCreatureBase@@J@Z, both PDBs); the call passes `*p` for `p`, the same pointer.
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
#define FABLE_RETAIL_CTCKRAKENTENTACLE_TRACK_PASS26
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CCREATUREACTION_TENTACLESTRIKEOUTOF_INLINE_CTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/CTCKrakenTentacle.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_TentacleStrikeOutOf.h"
#include "engine/CCreatureAction_TentacleStrikeLoop.h"

static FABLE_FORCEINLINE CTCKrakenTentacle* GetTentacle(const CIntelligentPointer<CThingCreatureBase>& creature)   // Fidelity: scaffolding, not retail; the unchecked lookup as one expression, as in the landed FrameUpdate 0x008CF460
{
    CTCKrakenTentacle* tentacle;
    creature.Get()->GetTC(TCI_KRAKEN_TENTACLE, &tentacle);
    return tentacle;
}

void CCreatureAction_TentacleStrikeLoop::FinishAction()
{
    CCombatActionBase::FinishAction();
    CTCKrakenTentacle* tentacle = GetTentacle(PCreature);
    if (!Interrupt && CWorld::GetFrame() - StartTick <= (long)(tentacle->GetTentacleDef().TentacleSmackDownTime * CMainGameComponent::GetConstantFPS()))
        PCreature.Get()->SetCurrentAction(CCreatureAction_TentacleStrikeLoop(*PCreature.Get(), StartTick));
    else
        PCreature.Get()->SetCurrentAction(CCreatureAction_TentacleStrikeOutOf(*PCreature.Get()));
}
