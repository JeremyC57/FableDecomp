// CCreatureAction_TrollWhackGroundBase::CCreatureAction_TrollWhackGroundBase(CThingCreatureBase& owner, CThingCreatureBase& target) -- the combat-action base for owner and target with action code 150 and an empty sound pair, then this class's vtable
// Leaf: ??0CCreatureAction_TrollWhackGroundBase@@QAE@AAVCThingCreatureBase@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00907FB0, 58 bytes, thiscall, `ret 8`, returns this. Vtable 0x0128E0EC.
// Identity (proven): it stores vtable 0x0128E0EC whose RTTI is .?AVCCreatureAction_TrollWhackGroundBase@@ (bases CCombatActionBase : CCreatureActionBase :
//   CBaseObject : CBaseClass, ghidra_out/rtti_bases.tsv); FableWin.pdb ??0CCreatureAction_TrollWhackGroundBase@@QAE@AAVCThingCreatureBase@@0@Z (donor 0x02B415C0);
//   no direct callers (an out-of-line inline COMDAT).
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, CThing&, long, const CSoundPair&) 0x00857F30.
// Shape (family K036, representative 0x008AE160): the CSoundPair() temporary's two zero words before the pushes, the base
//   call, the vtable store -- the landed CCreatureAction_CastBattleCharge 0x008CE290 base call without derived members.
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
#define FABLE_RETAIL_CCREATUREACTION_TROLLWHACKGROUNDBASE_CLASS
#define FABLE_RETAIL_CCREATUREACTION_TROLLWHACKGROUNDBASE_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_TrollWhackGroundBase.h"
CCreatureAction_TrollWhackGroundBase::CCreatureAction_TrollWhackGroundBase(CThingCreatureBase& creature, CThingCreatureBase& target)
    : CCombatActionBase(creature, target, 150, CSoundPair())
{
}
