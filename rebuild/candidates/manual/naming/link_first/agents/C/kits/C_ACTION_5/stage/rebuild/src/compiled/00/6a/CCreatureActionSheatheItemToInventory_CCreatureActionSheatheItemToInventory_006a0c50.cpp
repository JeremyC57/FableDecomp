// CCreatureAction_SheatheItemToInventory::CCreatureAction_SheatheItemToInventory(const CCreatureAction_SheatheItemToInventory& other) -- copy constructor: CCreatureActionBase copy, own vtable, add-ref copy of PFollowUpAction
// Leaf: ??0CCreatureAction_SheatheItemToInventory@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A0C50, length 57 bytes.
// Callees: CCreatureActionBase::CCreatureActionBase(const CCreatureActionBase&) @ 0x0062EBC0.
// Vtable: 0x0125C83C (CCreatureAction_SheatheItemToInventory, rtti-vtables.tsv). Called from the
// landed Clone @ 0x006A0C20 (`new T(*this)`, sizeof 0xb0).
// Shape: `other` in edi pushed for the base copy constructor; the derived vtable store; then the one
// derived member, PFollowUpAction (CCountedPointer<CCreatureActionBase>, PDB name), is copied by its
// inline copy constructor with the count block add-ref'd in place (`inc dword ptr [eax]`).
// Layout: retail places PFollowUpAction at +0xa8 (the PDB's +0xb4 sits 12 bytes high, the retail
// CCreatureActionBase being 0xa8 bytes, not the PDB's 0xb4); no engine header exists for this class.
// engine/CCreatureActionBase.h is that 0xb4-byte PDB layout, so the base is a local opaque 0xa8-byte model
// (polymorphic, with its out-of-line copy constructor).
// The manifest label "CScriptGameResourceObjectScriptedThingBase" is propagated (the vtable names the class).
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
#define FABLE_RETAIL_CCREATUREACTION_SHEATHEITEMTOINVENTORY_COPYCTOR_DECL
#define FABLE_RETAIL_CCREATUREACTION_SHEATHEITEMTOINVENTORY_IMPLICIT_DTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_SheatheItemToInventory.h"
CCreatureAction_SheatheItemToInventory::CCreatureAction_SheatheItemToInventory(const CCreatureAction_SheatheItemToInventory& other)
    : CCreatureActionBase(other)
    , PFollowUpAction(other.PFollowUpAction)
{
}

namespace {
void ReferenceDestructor(CCreatureAction_SheatheItemToInventory& action) { action.CCreatureAction_SheatheItemToInventory::~CCreatureAction_SheatheItemToInventory(); }   // unused: with it the compiler expands the implicit destructor in the deleting destructor, as Fable.exe has it
}
