// CCreatureAction_HobbeSpellcasterAim::CCreatureAction_HobbeSpellcasterAim() -- default constructor
// Leaf: ??0CCreatureAction_HobbeSpellcasterAim@@QAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F5A70, length 39 bytes (+ int3 padding).
// Callees: the aim-action base constructor @ 0x008BFB00 (itself CCreatureActionBase(0x32) +
// vtable 0x0127F614, CCreatureAction_GenericAimProjectileWeapon in rtti-vtables.tsv), then
// CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10 for the member at +0x114
// followed by its inline CIntelligentPointer vtable store (0x01238C6C). Own vtable 0x01263CF4
// (CCreatureAction_HobbeSpellcasterAim). The manifest label (CAIStateGroupBehaviourBase ctor)
// is propagated garbage; the class is read off the vtable.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's 81 slots.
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
#define FABLE_RETAIL_CCREATUREACTION_GENERICAIMPROJECTILEWEAPON_PROTOTYPE
#define FABLE_RETAIL_VT_CCREATUREACTION_GENERICAIMPROJECTILEWEAPON
#define FABLE_RETAIL_CCREATUREACTION_HOBBESPELLCASTERAIM_INLINE_CTOR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_HobbeSpellcasterAim.h"
namespace {
#pragma inline_depth(0)
void* ReferenceConstructor() { return new CCreatureAction_HobbeSpellcasterAim(); }   // the constructor is inline in the class: this makes the compiler write its copy
#pragma inline_depth()
}
