// CCreatureAction_TrollAngryGroundPound::PerformAction() -- the base troll ground whack, then the creature is made immune to attack
// Leaf: ?PerformAction@CCreatureAction_TrollAngryGroundPound@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008C63A0, 25 bytes, thiscall. Identity: slot 3 of vftable 0x0128E23C (RTTI .?AVCCreatureAction_TrollAngryGroundPound@@ :
//   CCreatureAction_TrollWhackGroundBase); Ego_r.pdb 0x008FEC00 + FableWin.pdb 0x02A28380 ?PerformAction@CCreatureAction_TrollAngryGroundPound@@UAEXXZ.
// Body: CCreatureAction_TrollWhackGroundBase::PerformAction() expanded (retail 0x008C6390 is `jmp WhackGround`, so the inlined copy is `call 0x008C61C0`),
//   then PCreature (CCreatureActionBase +0x08, CIntelligentPointer<CThingCreatureBase>; GetPItem 0x00A01B50) as the AI creature, and
//   CThingAICreature::SetAsImmuneToAttack(true) (FableWin ?SetAsImmuneToAttack@CThingAICreature@@QAEX_N@Z 0x02845660, inline: `or byte [+1C8h],40h`).
//   The +0x1C8 member is the CThingAICreature bitfield byte (Ego_r.pdb CThingAICreature +0x1F8: PerformingVillageTaskFlag .. ImmuneToAttack bit 6 ..
//   EnableCreatureAutoPlacing; retail +0x1C8, engine/CThingAICreature.h), not a pad guess. The troll is a CThingAICreature (static_cast: no adjustment).
// Port + respell (agent BEH49, 2026-12-07, run uTG): was the made-up ?PerformAction@CCreatureAction_TrollAngryGroundPound_Methods@@QAEXXZ over a
//   row-local derived `_Methods` struct, a made-up DoBase() and a padded CBaseObject with `flags` at +0x1C8; now the member on the shared headers
//   (engine/CCreatureAction_TrollAngryGroundPound.h _VIRTUAL_MODEL, slot 3) with the base body through the new
//   FABLE_RETAIL_CCREATUREACTION_TROLLWHACKGROUNDBASE_PERFORMACTION_BODY opt-in. Callees: ?WhackGround@CCreatureAction_TrollWhackGroundBase@@AAEXXZ
//   0x008C61C0, ?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ 0x00A01B50 (both bound).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_IMMUNETOATTACK
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_MAZE_DEFENSIVE_MELEE_PASS27
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_CCREATUREACTION_TROLLWHACKGROUNDBASE_CLASS
#define FABLE_RETAIL_CCREATUREACTION_TROLLWHACKGROUNDBASE_PERFORMACTION_BODY
#define FABLE_RETAIL_CCREATUREACTION_TROLLANGRYGROUNDPOUND_VIRTUAL_MODEL
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CCreatureAction_TrollAngryGroundPound.h"

void CCreatureAction_TrollAngryGroundPound::PerformAction()
{
    CCreatureAction_TrollWhackGroundBase::PerformAction();
    static_cast<CThingAICreature*>(PCreature.Get())->SetAsImmuneToAttack(true);
}
