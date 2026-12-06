// CAIStateGroup_CleanHouse::InitStateGroup(const CWorld&, CThingAICreature&) -- reset, then register with the idle scheduler
// Leaf: ?InitStateGroup@CAIStateGroup_CleanHouse@@MAEXABVCWorld@@AAVCThingAICreature@@@Z
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00917AF0, length 87 bytes (+ int3 padding).
// Callees: CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020 (on the creature's
// interface map at +0x44, key by address), CTCIdleScheduler::RegisterIdleStateGroup
// (CAIStateGroupBase*, EIdleStateGroup 2) @ 0x00801920.
// The four members are zeroed first (+0x24 byte, +0x20 long, +0x14, +0x15 bytes: source order).
// Then the creature's component lookup for interface type 0xd3 (CTCIdleScheduler) is inlined
// (`GetInterface(type, &out)`, __forceinline): the presence bitset at +0x20 tested as a branch
// (dword words: `test dword ptr [eax+38h],80000h` is bit 0xd3; a `!= 0` bool value would come
// out as shr/and) and, when set, the sorted vector map's lower bound with the key copied into a
// named local (the `mov [esp+14h],0D3h` slot; comparing against the constant parameter keeps the
// immediate compare) -- end or a larger key -> the end entry. The out pointer is what leaves the
// component in eax before the pushes. Same shape as the landed GetInterface rows.
// wfr3 C22 (u8): the row-local CTCIdleScheduler (RegisterIdleStateGroup(CAIStateGroupBase*, long)) is engine/CTCIdleScheduler.h, whose
//   ?RegisterIdleStateGroup@CTCIdleScheduler@@QAEXPAVCAIStateGroupBase@@W4EIdleStateGroup@@@Z (Ego_r / FableWin; retail 0x00801920, the
//   target's own landed self) takes the MS forward enum EIdleStateGroup (no engine header defines its enumerators: the value 2 is cast);
//   engine/ETCInterfaceType.h (included by the header) replaces the row-local empty enum.
// Respell + port (agent BEH12, 2026-12-06; NAME_FIXES PRIORITY beh10 / beh11): Ego_r.pdb + FableWin.pdb
//   ?InitStateGroup@CAIStateGroup_CleanHouse@@MAEXABVCWorld@@AAVCThingAICreature@@@Z (protected virtual; the Clean-family slot 13 of retail vftable
//   0x01289A9C, cf. 0x009174D0 CAIStateGroup_Clean::InitStateGroup). Was a row-local pad class with a (CAIBrain&, CThingAICreature&) signature
//   and made-up member names; now a member of engine/CAIStateGroup_CleanHouse.h's landed _VIRTUAL_MODEL (: engine/CAIStateGroup_Clean.h, the
//   Ego_r.pdb members Cleaning +0x14, KneelingIntoCleaning +0x15, GroundFloorZPos +0x20, Initialised +0x24; the first argument is unused) and
//   the component lookup is CThing::GetTC through engine/CThing.h's GETTC_EXPANDED branch, as the landed 0x009365E0 MinionWatchFires does.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_CLEANHOUSE_VIRTUAL_MODEL
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCIdleScheduler.h"
#include "engine/CAIStateGroup_CleanHouse.h"

void CAIStateGroup_CleanHouse::InitStateGroup(const CWorld&, CThingAICreature& creature)
{
    Initialised = false;
    GroundFloorZPos = 0.0f;
    Cleaning = false;
    KneelingIntoCleaning = false;
    CTCIdleScheduler* scheduler;
    if (creature.GetTC(&scheduler))
        scheduler->RegisterIdleStateGroup(this, (EIdleStateGroup)2);
}
