// CCreatureAction_DragonFireBlastLeft::CCreatureAction_DragonFireBlastLeft(CThingCreatureBase& creature, CThing& target) -- the base constructor with both arguments, then this class's vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00953780, 32 bytes (+ int3 padding), thiscall, `ret 8`. Vtable 0x0129422C.
// Identity (proven): CCreatureAction_DragonFireBlastLeft::CCreatureAction_DragonFireBlastLeft(CThingCreatureBase& creature, CThing& target); evidence: the stored vtable 0x0129422C's RTTI is CCreatureAction_DragonFireBlastLeft (<- CCreatureAction_DragonFireBlastBase <- CCombatActionBase <- CCreatureActionBase); the base call is CCreatureAction_DragonFireBlastBase(CThingCreatureBase&, CThing&) 0x00953630; built by CAIStateGroup_JackDragon::UpdateHover 0x00951FB0; FableWin.pdb ??0CCreatureAction_DragonFireBlastLeft@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z.
// Label: the manifest's "CDrawAutoPickups" is propagated (family J100: five byte-identical two-argument forwarding constructors;
//   retail has no identical-code folding).
// Callees: CCreatureAction_DragonFireBlastBase::CCreatureAction_DragonFireBlastBase(CThingCreatureBase&, CThing&) 0x00953630.
// Layout: the base 0x00953630 builds the CCombatActionBase part, stores its own vtable 0x01293F9C and constructs its CIntelligentPointer PShot (+0x114). Local polymorphic partial views (the engine headers of this chain, where they exist, are Ego_r layouts
//   with the vptr as a data word); the class adds no members.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_VT_CCREATUREACTION_DRAGONFIREBLASTLEFT
#define FABLE_RETAIL_VT_CCREATUREACTION_DRAGONFIREBLASTBASE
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
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CCREATUREACTION_DRAGONFIREBLASTLEFT_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_DragonFireBlastLeft.h"
CCreatureAction_DragonFireBlastLeft::CCreatureAction_DragonFireBlastLeft(CThingCreatureBase& owner, CThing& target)
    : CCreatureAction_DragonFireBlastBase(owner, target)
{
}
