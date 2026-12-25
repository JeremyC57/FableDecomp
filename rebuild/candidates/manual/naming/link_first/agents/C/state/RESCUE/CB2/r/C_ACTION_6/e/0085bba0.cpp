// CCreatureActionHeroRunningStop::CCreatureActionHeroRunningStop(CThingCreatureBase&) -- base CCombatActionBase(owner, 0, zeroed CSoundPair)
// Leaf: ??0CCreatureActionHeroRunningStop@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0085BBA0, length 49 bytes (+ int3 padding).
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030.
// Vtable 0x012767EC: rtti-vtables.tsv .?AVCCreatureActionHeroRunningStop@@ (the class this constructor builds).
// Naming (NF457): this is ??0CCreatureActionHeroRunningStop@@QAE@AAVCThingCreatureBase@@@Z (Ego_r + FableWin name sets), was
//   ??0CCombatAction_GenericResponseToDecapitation@@QAE@PAVCThingCreatureBase@@@Z (a propagated label). Evidence: the constructor stores
//   vftable 0x012767EC = RTTI CCreatureActionHeroRunningStop (retail `ret 4`, one 4-byte argument); the row sits among the landed
//   CCreatureActionHeroRunningStop members (Initialise 0x0085B8B0, IsClearingMovementVector 0x0085BC00, ??_G 0x0085BC60, Clone 0x0085BD20,
//   whose vftable is 0x012767EC); the Decapitation constructor is 0x0066A560 (stores its own vftable 0x0125AD94, bound by its caller
//   0x00667450). No retail call or reference reaches 0x0085BBA0. A reference passes the same pointer, so the object is unchanged but for the names.
// Shape: the action code is 0, so VC reuses the `xor eax,eax` of the sound pair for the pushed code, and the
// two zero stores of the pair are sunk below the pushes (`push ecx ; push eax ; push edx ; mov [esp+10h],eax ;
// mov [esp+14h],eax ; call`).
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
#define FABLE_RETAIL_CCREATUREACTIONHERORUNNINGSTOP_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTIONHERORUNNINGSTOP_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureActionHeroRunningStop.h"
CCreatureActionHeroRunningStop::CCreatureActionHeroRunningStop(CThingCreatureBase& creature)
    : CCombatActionBase(creature, 0, CSoundPair())
{
}
