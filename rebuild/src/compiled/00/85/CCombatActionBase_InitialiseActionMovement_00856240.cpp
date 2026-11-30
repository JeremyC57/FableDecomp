// CCombatActionBase::InitialiseActionMovement() -- CCombatActionBase's override sets up no action movement of its own (an empty body)
// Leaf: ?InitialiseActionMovement@CCombatActionBase@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00856240, 1 byte (`ret`), thiscall.
// Identity (NF516, F515-2): slot 61 of CCombatActionBase's own vftable 0x01259E44, and slot 61 of every one of the 303 vftables that hold
//   this address, each of a class that is CCombatActionBase or derives from it (rtti-vtables-full.tsv, ghidra_out/rtti_bases.tsv); the base
//   CCreatureActionBase's own slot 61 is 0x00692C80 (?InitialiseActionMovement@CCreatureActionBase@@MAEXXZ, landed), so this address is
//   CCombatActionBase's override (RHP7-10). Ego_r.pdb + FableWin.pdb ?InitialiseActionMovement@CCombatActionBase@@MAEXXZ (protected virtual);
//   the Ego_r CCombatActionBase.cpp order puts it just before GetLastTimeThroughCurrentAnimation 0x00856250 (that landed row's Identity line).
//   Was the free stand-in ?CCombatActionBase_InitialiseActionMovement@@YIXXZ (tracker rtti_identified).
// Model: engine/CCombatActionBase.h's base branch (the one CCreatureActionBase.h precedes) with the landed
//   FABLE_RETAIL_JACKDRAGON_NATIVE_ACTION_SLOTS_PASS27 opt-in, which declares the member protected virtual (declarations only). No
//   constructor or destructor is defined here, so no vftable is emitted.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_JACKDRAGON_NATIVE_ACTION_SLOTS_PASS27
#include "fable_string.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"

void CCombatActionBase::InitialiseActionMovement()
{
}
