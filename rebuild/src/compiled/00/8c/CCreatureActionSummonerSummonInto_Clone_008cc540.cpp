// CCreatureAction_SummonerSummonInto::Clone() const -- `return new CCreatureAction_SummonerSummonInto(*this);` with the implicit copy constructor inlined (CCombatActionBase copy constructor, vftable store)
// Leaf: ?Clone@CCreatureAction_SummonerSummonInto@@UBEPAVCCreatureActionBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008CC540, 47 bytes: operator new(0x114) 0x00BFEA1A, null test, CCombatActionBase(const CCombatActionBase&) 0x0062F3B0, C's vftable store;
//   a public const virtual __thiscall returning CCreatureActionBase* (0 when the allocation fails).
// Identity (NF425, 2026-11-25): self ?Clone@CCreatureAction_SummonerSummonInto@@UBEPAVCCreatureActionBase@@XZ: RTTI placement +
//   Ego_r 0x00903A70 / FableWin 0x029F0850; base copy constructor ??0CCombatActionBase@@QAE@ABV0@@Z 0x0062F3B0 (Ego_r/FableWin; MELEE_COPYCTOR opt-in).
// Port (agent BEH41, uSI): the row-local class (header debt, NF427) replaced by the shared engine/CCreatureAction_SummonerSummonInto.h
//   (agent BEH40 uSS; `_OVERRIDES` declares slot 4 FinishAction and slot 11 Clone). The prelude is the landed ctor 0x008CBCF0's text verbatim
//   (the CCombatActionBase MELEE branch with the override opt-ins of the landed 0x00955620 plus TARGETCTOR), so this object's ??_7 /
//   ??_G pick-any copies equal the ctor's: ??_7CCreatureAction_SummonerSummonInto@@6B@ binds all 81 slots as retail 0x01282E34. The same
//   prelude text is in the four rows of the class (ctor 0x008CBCF0, Clone 0x008CC540, FinishAction 0x008CB060, deleting destructor 0x008CC410).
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

CCreatureActionBase* CCreatureAction_SummonerSummonInto::Clone() const
{
    return new CCreatureAction_SummonerSummonInto(*this);
}
