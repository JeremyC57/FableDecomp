// CCreatureAction_SummonerSummonInto::`scalar deleting destructor'(unsigned int flags) -- the implicit destructor (a direct call to
//   ~CCombatActionBase 0x0062E900, no own vtable store), then free the object when bit 0 is set; returns this
// Leaf: ??_GCCreatureAction_SummonerSummonInto@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008CC410, 30 bytes, thiscall, `ret 4`; vftable 0x01282E34 slot 0 (RTTI .?AVCCreatureAction_SummonerSummonInto@@),
//   its only reference.
// Port + respell (agent BEH41, uSI): was the free __fastcall stand-in ?CCreatureAction_SummonerSummonInto_scalar_deleting_destructor@@YIPAX
//   PAVCCreatureAction_SummonerSummonInto@@HI@Z over a one-word row-local class and a row-local ~CCombatActionBase model; now the member the
//   compiler emits for the shared header class engine/CCreatureAction_SummonerSummonInto.h (the Nymph 0x008CA9A0 recipe, landing agentNF255).
//   The landed ctor 0x008CBCF0's object already emits this ??_G instruction- and relocation-identical to retail (landing beh40 uSS pk detail).
// Fidelity: scaffolding, not retail (nf86 / nf88 pattern, the 0x009568E0 recipe): the deleting destructor is a compiler-emitted COMDAT
//   that VC7.1 emits with the vtable. The class's constructor is out of line (row 0x008CBCF0), so the anonymous-namespace helper below
//   expands the implicit copy constructor instead (its vtable store); this object then emits ??_7 and ??_G pick-any, as the other three
//   rows of the class do (the same prelude text). Internal to this TU; never called.
// Vtable: ??_7CCreatureAction_SummonerSummonInto@@6B@ (81 slots, retail 0x01282E34); the prelude is the landed ctor 0x008CBCF0's text verbatim.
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
#define FABLE_RETAIL_CCREATUREACTION_SUMMONERSUMMONINTO
#define FABLE_RETAIL_CCREATUREACTION_SUMMONERSUMMONINTO_OVERRIDES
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
#include "engine/CCreatureAction_SummonerSummonInto.h"
#include <new>

namespace {
void ReferenceSummonerSummonIntoVtable(void* where, const CCreatureAction_SummonerSummonInto& other)
{
    new (where) CCreatureAction_SummonerSummonInto(other);
}
}
