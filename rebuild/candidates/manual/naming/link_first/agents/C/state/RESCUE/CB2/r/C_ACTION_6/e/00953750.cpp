// CCreatureAction_DragonFireBlastForward::CCreatureAction_DragonFireBlastForward(CThingCreatureBase& creature, CThing& target) -- the base constructor with both arguments, then this class's vtable
// Leaf: ??0CCreatureAction_DragonFireBlastForward@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00953750, 32 bytes (+ int3 padding), thiscall, `ret 8`. Vtable 0x012940E4.
// Identity (proven): CCreatureAction_DragonFireBlastForward::CCreatureAction_DragonFireBlastForward(CThingCreatureBase& creature, CThing& target); evidence: the stored vtable 0x012940E4's RTTI is CCreatureAction_DragonFireBlastForward (<- CCreatureAction_DragonFireBlastBase <- CCombatActionBase <- CCreatureActionBase); the base call 0x00953630 stores CCreatureAction_DragonFireBlastBase's vtable 0x01293F9C; built by CAIStateGroup_JackDragon::UpdateHover 0x00951FB0; FableWin.pdb ??0CCreatureAction_DragonFireBlastForward@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z.
// Label: the manifest's "CDrawAutoPickups" is propagated (family J100: five byte-identical two-argument forwarding constructors;
//   retail has no identical-code folding).
// Callees: CCreatureAction_DragonFireBlastBase::CCreatureAction_DragonFireBlastBase(CThingCreatureBase&, CThing&) 0x00953630.
// Layout: the base 0x00953630 builds the CCombatActionBase part, stores its own vtable 0x01293F9C and constructs its CIntelligentPointer PShot (+0x114). Local polymorphic partial views (the engine headers of this chain, where they exist, are Ego_r layouts
//   with the vptr as a data word); the class adds no members.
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
#define FABLE_RETAIL_CCREATUREACTION_DRAGONFIREBLASTBASE
#define FABLE_RETAIL_JACKDRAGON_HOVER_PASS27
#define FABLE_RETAIL_JACKDRAGON_NATIVE_ACTION_SLOTS_PASS27
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CCREATUREACTION_DRAGONFIREBLASTFORWARD_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_DragonFireBlastForward.h"
CCreatureAction_DragonFireBlastForward::CCreatureAction_DragonFireBlastForward(CThingCreatureBase& creature, CThing& target)
    : CCreatureAction_DragonFireBlastBase(creature, target)
{
}
