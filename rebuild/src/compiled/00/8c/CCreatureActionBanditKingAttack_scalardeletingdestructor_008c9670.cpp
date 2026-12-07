// CCreatureAction_BanditKingAttack::`scalar deleting destructor'(unsigned int flags) -- the implicit destructor (a direct call to
//   ~CCombatActionBase 0x0062E900, no own vtable store), then free the object when bit 0 is set; returns this
// Leaf: ??_GCCreatureAction_BanditKingAttack@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008C9670, 30 bytes, thiscall, `ret 4`; vftable 0x01281B0C slot 0 (RTTI .?AVCCreatureAction_BanditKingAttack@@),
//   its only reference.
// Port + respell (agent BEH42, uBA): was the free __fastcall stand-in ?CCreatureAction_BanditKingAttack_scalar_deleting_destructor@@YIPAX
//   PAVCCreatureAction_BanditKingAttack@@HI@Z over a one-word row-local class and a row-local ~CCombatActionBase model; now the member the
//   compiler emits for the shared header class engine/CCreatureAction_BanditKingAttack.h (the uSI 0x008CC410 / Nymph 0x008CA9A0 recipe).
//   The landed ctor 0x008C9410 and Clone 0x008C97E0 objects already emit this ??_G byte-identical to retail (landing beh41 uBK, vtgate2 slot 0).
// Fidelity: scaffolding, not retail (nf86 / nf88 pattern, the 0x009568E0 recipe): the deleting destructor is a compiler-emitted COMDAT
//   that VC7.1 emits with the vtable. The class's constructor is out of line (row 0x008C9410), so the anonymous-namespace helper below
//   expands the implicit copy constructor instead (its vtable store); this object then emits ??_7 and ??_G pick-any, as the ctor and Clone
//   rows of the class do (the same prelude text). Internal to this TU; never called.
// Vtable: ??_7CCreatureAction_BanditKingAttack@@6B@ (81 slots, retail 0x01281B0C); the prelude is the landed Clone 0x008C97E0's text verbatim.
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
#include <new>

namespace {
void ReferenceBanditKingAttackVtable(void* where, const CCreatureAction_BanditKingAttack& other)
{
    new (where) CCreatureAction_BanditKingAttack(other);
}
}
