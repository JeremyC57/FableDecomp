// CCreatureAction_ScorpionChargeInto::CCreatureAction_ScorpionChargeInto(CThingCreatureBase& creature, CThing& target, float charge_distance) --
// Leaf: ??0CCreatureAction_ScorpionChargeInto@@QAE@AAVCThingCreatureBase@@AAVCThing@@M@Z
// base CCombatActionBase(creature, target, 150, GetSoundPair(creature, "SWORD_SWING")), an empty PObstruction, then ChargeDistance
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C4E20, length 114 bytes (+ int3 padding), `ret 0Ch`. Vtable 0x01280ED4.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, CCombatActionBase::GetSoundPair @ 0x008561A0, CCombatActionBase::
//   CCombatActionBase(CThingCreatureBase&, CThing&, long, const CSoundPair&) @ 0x00857F30, CCharString::~CCharString @ 0x0099EAE0,
//   CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10.
// Shape: after the vtable store the CIntelligentPointer member at +0x118 is built (base ctor, then its vtable 0x01238C6C), and the float is
//   stored to +0x114 last (a body assignment: scalars stored after member constructors are body code).
// NF39 (2026-11-16): moved off its local CCombatActionBase / CCharString / CSoundPair / class models (pointer arguments, a `long` third argument)
//   onto the shared engine/CCreatureAction_ScorpionChargeInto.h (opt-in FABLE_RETAIL_CCREATUREACTION_SCORPIONCHARGEINTO, which names 0x008C4E20:
//   ChargeDistance float +0x114, PObstruction +0x118) and engine/CCombatActionBase.h (SOUNDCTOR: GetSoundPair; new TARGETCTOR: the Ego_r.pdb
//   (creature, target, priority, sound) constructor 0x00857F30). Evidence: Ego_r.pdb ??0CCreatureAction_ScorpionChargeInto@@QAE@AAVCThingCreatureBase@@AAVCThing@@M@Z
//   (references, float stored as ChargeDistance); CAIStateGroup_ScorpionKing::UpdateCombat 0x0097BDA0 already binds it.
// Defines: the landed 0x0097BDA0 UpdateCombat preamble + SOUNDCTOR + TARGETCTOR.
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
#define FABLE_RETAIL_CCREATUREACTION_SCORPIONCHARGEINTO
#define FABLE_RETAIL_CCREATUREACTION_SCORPIONCHARGEINTO_INITIALISE
#define FABLE_RETAIL_CCREATUREACTION_SCORPIONCHARGEINTO_RTTI_DECLS
#define FABLE_RETAIL_VT_CCREATUREACTION_SCORPIONCHARGEINTO
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_ScorpionChargeInto.h"
CCreatureAction_ScorpionChargeInto::CCreatureAction_ScorpionChargeInto(CThingCreatureBase& creature, CThing& target, float charge_distance)
    : CCombatActionBase(creature, target, 150, GetSoundPair(creature, "SWORD_SWING"))
{
    ChargeDistance = charge_distance;
}
