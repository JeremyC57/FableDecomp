// CCreatureAction_TrollProjectileAttack::CCreatureAction_TrollProjectileAttack(CThingCreatureBase&, CThingCreatureBase&, const CCharString&) -- the out-of-line
//   constructor: CCreatureAction_TrollWhackGroundBase(creature, target), the vtable, OverriddenAnim = true, AnimName copied from the argument
// Leaf: ??0CCreatureAction_TrollProjectileAttack@@QAE@AAVCThingCreatureBase@@0ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009080B0, 81 bytes, thiscall, `ret 0Ch`; vtable 0x0128E3AC.
// Name: FableWin.pdb only (one PDB, used as proven; 0x02B41A50) ??0CCreatureAction_TrollProjectileAttack@@QAE@AAVCThingCreatureBase@@0ABVCCharString@@@Z (public).
// Callees: ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z 0x00857F30 (through the inline CCreatureAction_TrollWhackGroundBase
//   ctor), ??0CCharString@@QAE@ABV0@@Z 0x0099EC30 (the AnimName copy).
// Port + respell (agent BEH49, 2026-12-07, run uTP): was the pointer form ??0CCreatureAction_TrollProjectileAttack@@QAE@PAVCThingCreatureBase@@PAVCThing@@ABVCCharString@@@Z
//   over a row-local class; now the PDB reference form on the shared action header (_VIRTUAL_MODEL + the new _CTOR / _ANIMNAME opt-ins), the uAC2 form
//   (TrollTunnel 0x00908160). Its vftable's made-up slot selves (Clone 0x009085B0, GetEffectName 0x00908140) and its caller 0x009079C0 are ported in this run.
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
#define FABLE_RETAIL_CCREATUREACTION_TROLLWHACKGROUNDBASE_CLASS
#define FABLE_RETAIL_CCREATUREACTION_TROLLWHACKGROUNDBASE_INLINE_CTOR
#define FABLE_RETAIL_CCREATUREACTION_TROLLPROJECTILEATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_TROLLPROJECTILEATTACK_ANIMNAME
#define FABLE_RETAIL_CCREATUREACTION_TROLLPROJECTILEATTACK_CTOR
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

CCreatureAction_TrollProjectileAttack::CCreatureAction_TrollProjectileAttack(CThingCreatureBase& creature, CThingCreatureBase& target, const CCharString& animName)
    : CCreatureAction_TrollWhackGroundBase(creature, target)
    , OverriddenAnim(true)
    , AnimName(animName)
{
}
