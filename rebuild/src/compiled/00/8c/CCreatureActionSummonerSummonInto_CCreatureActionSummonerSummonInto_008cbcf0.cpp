// CCreatureAction_SummonerSummonInto::CCreatureAction_SummonerSummonInto(CThingCreatureBase& creature, CThing& target) -- combat action
//   on the target with a default (zeroed) sound pair, priority 150, animation "SUMMON_INTO".
// Leaf: ??0CCreatureAction_SummonerSummonInto@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008CBCF0, 95 bytes, `ret 8`. Vtable 0x01282E34 (rtti-vtables.tsv: CCreatureAction_SummonerSummonInto).
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, CThing&, long, const CSoundPair&) 0x00857F30 (the inline CSoundPair()
//   zeroes two dwords on the stack), CCharString::CCharString(const char*, long) 0x0099EBF0, CCombatActionBase::SetCombatAnimation(const
//   CCharString&) 0x008574D0, CCharString::~CCharString 0x0099EAE0.
// Port + respell (agent BEH40, uSS): was ??0CCreatureAction_SummonerSummonInto@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z on row-local
//   CSoundPair / CCombatActionBase / class models (a one-slot `v00` vtable model). Ego_r.pdb 0x00903480 + FableWin.pdb 0x029F0790 spell
//   the references (`ret 8`: two pointer-sized arguments either way). Now on the new engine/CCreatureAction_SummonerSummonInto.h and the
//   prelude of the landed NymphSummonOutOf ctor 0x008CA600 (the CCombatActionBase MELEE branch with the landed override opt-ins), plus
//   TARGETCTOR for the base constructor, so the emitted ??_7CCreatureAction_SummonerSummonInto@@6B@ binds every slot as retail.
// Shape: a scoped named CCharString for the animation (a bare temporary reuses eax, GOTCHAS).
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

CCreatureAction_SummonerSummonInto::CCreatureAction_SummonerSummonInto(CThingCreatureBase& creature, CThing& target)
    : CCombatActionBase(creature, target, 150, CSoundPair())
{
    {
        CCharString name("SUMMON_INTO", -1);
        SetCombatAnimation(name);
    }
}
