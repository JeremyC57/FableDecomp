// CCreatureAction_TrollProjectileAttack::Clone() const -- a heap copy of the action through the implicit copy constructor
// Leaf: ?Clone@CCreatureAction_TrollProjectileAttack@@UBEPAVCCreatureActionBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009085B0, thiscall. Identity: slot 11 of vftable 0x0128E3AC; Ego_r.pdb 0x0092EAE0 + FableWin.pdb 0x02B41AE0
//   ?Clone@CCreatureAction_TrollProjectileAttack@@UBEPAVCCreatureActionBase@@XZ (public virtual const).
// Callees: operator new 0x00BFEA1A, ??0CCombatActionBase@@QAE@ABV0@@Z 0x0062F3B0 and ??0CCharString@@QAE@ABV0@@Z 0x0099EC30 (the implicit copy constructor
//   expanded: base copy, vtable, OverriddenAnim, AnimName).
// Port + respell (agent BEH49, 2026-12-07, run uTP): was ?Clone@CCreatureAction_TrollProjectileAttack@@QAEPAVCCombatActionBase@@XZ (non-virtual, wrong return
//   type: in no PDB set) over a row-local class; now the virtual member on engine/CCreatureAction_TrollProjectileAttack.h (_VIRTUAL_MODEL + _ANIMNAME), the
//   landed Clone form (0x00908750).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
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
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_TROLLPROJECTILEATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_TROLLPROJECTILEATTACK_ANIMNAME
#define FABLE_RETAIL_CCREATUREACTION_TROLLWHACKGROUNDBASE_CLASS
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CCreatureAction_TrollProjectileAttack.h"

CCreatureActionBase* CCreatureAction_TrollProjectileAttack::Clone() const
{
    return new CCreatureAction_TrollProjectileAttack(*this);
}
