// CCreatureAction_BanditKingAttack::CCreatureAction_BanditKingAttack(CThingCreatureBase& creature, CThingCreatureBase& target, const CCharString& animName,
//   bool faceTarget, bool forceCauseRecoil) -- base CCombatActionBase(creature, target, 150, GetSoundPair(creature, "SWORD_SWING")), own vtable
//   (0x01281B0C), FaceTarget / ForceCauseRecoil from the two flags, then SetCombatAnimation(animName)
// Leaf: ??0CCreatureAction_BanditKingAttack@@QAE@AAVCThingCreatureBase@@0ABVCCharString@@_N2@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C9410, 119 bytes (+ int3 padding), `ret 14h` (five arguments).
// Callees: CCharString::CCharString(const char*, long) 0x0099EBF0, CCombatActionBase::GetSoundPair 0x008561A0 (protected static __fastcall,
//   ?GetSoundPair@CCombatActionBase@@KI?AVCSoundPair@@ABVCThingCreatureBase@@ABVCCharString@@@Z), CCombatActionBase::CCombatActionBase(CThingCreatureBase&,
//   CThing&, long, const CSoundPair&) 0x00857F30, CCharString::~CCharString 0x0099EAE0, CCombatActionBase::SetCombatAnimation(const CCharString&) 0x008574D0.
// Port + respell (agent BEH41, uBK): was ??0CCreatureAction_BanditKingAttack@@QAE@PAVCThingCreatureBase@@PAVCThing@@ABVCCharString@@_N3@Z on row-local
//   CCharString / CSoundPair / CCombatActionBase / class models (a one-slot `v00` vtable model). Ego_r.pdb 0x00900C60 + FableWin.pdb 0x02A098C0 spell
//   the references, the target a CThingCreatureBase& (`0` back-reference); both pass a pointer, so the bytes are unchanged. Now on
//   engine/CCreatureAction_BanditKingAttack.h (VIRTUAL_MODEL: the class's own overrides, slots 11 / 19 / 29 / 46 / 73; add-only `_CTOR` and `_NATURAL_TAIL`) and the
//   prelude of the landed SummonerSummonInto ctor 0x008CBCF0 (the CCombatActionBase MELEE branch with the landed override opt-ins) without that
//   class's lines: retail vftable 0x01281B0C equals NymphSummonOutOf's 0x01282354 except slots 0 (own ??_G 0x008C9670), 4 (base FinishAction
//   0x00859A20: no override here), 11 / 19 / 29 / 46 / 73 (VIRTUAL_MODEL), so the emitted ??_7CCreatureAction_BanditKingAttack@@6B@ binds every slot as retail.
// Shape: the sound name is an implicit conversion temporary (built first, re-addressed with `lea`); the 8-byte CSoundPair result lands in a frame
//   temporary through the hidden pointer and goes by reference to the base; the two flag bytes (init-list members) sink below the vtable store.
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
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGATTACK_NATURAL_TAIL
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGATTACK_CTOR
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
#include "engine/CCreatureAction_BanditKingAttack.h"

CCreatureAction_BanditKingAttack::CCreatureAction_BanditKingAttack(CThingCreatureBase& creature, CThingCreatureBase& target, const CCharString& animName, bool faceTarget, bool forceCauseRecoil)
    : CCombatActionBase(creature, target, 150, GetSoundPair(creature, "SWORD_SWING"))
    , FaceTarget(faceTarget)
    , ForceCauseRecoil(forceCauseRecoil)
{
    SetCombatAnimation(animName);
}
