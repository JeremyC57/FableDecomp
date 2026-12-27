// CCreatureAction_JackScream::CCreatureAction_JackScream(const CCreatureAction_JackScream& other) -- copy constructor: CCombatActionBase copy, own vtable, add-ref copy of PModeCountedPointer
// Leaf: ??0CCreatureAction_JackScream@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009775F0, length 57 bytes.
// Callees: CCombatActionBase::CCombatActionBase(const CCombatActionBase&) @ 0x0062F3B0.
// Vtable: 0x01297CB4 (CCreatureAction_JackScream, rtti-vtables.tsv). Called from the landed Clone
// @ 0x009775C0 (`new T(*this)`, sizeof 0x11c).
// Shape: `other` in edi pushed for the base copy constructor; the derived vtable store; then the one
// derived member, PModeCountedPointer (CCountedPointer<NCreatureMode::CModeJackOfBladesScream>, PDB
// name), is copied by its inline copy constructor with the count block add-ref'd in place.
// Layout: retail places the counted pointer at +0x114 (engine/CCreatureAction_JackScream.h, from the
// PDB, has it at +0x12c with sizeof 0x134: the retail CCombatActionBase is 0x114 bytes), which
// the shared header follows under its constructors switch.
// The manifest label "CScriptGameResourceObjectScriptedThingBase" is propagated (the vtable names the class).
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_VT_CCREATUREACTION_JACKSCREAM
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
#define FABLE_RETAIL_JACK_STAGE3_ACTIONS_PASS26
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CCREATUREACTION_JACKSCREAM_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_JackScream.h"
CCreatureAction_JackScream::CCreatureAction_JackScream(const CCreatureAction_JackScream& other)
    : CCombatActionBase(other)
    , PModeCountedPointer(other.PModeCountedPointer)
{
}

namespace {
void ReferenceDestructor(CCreatureAction_JackScream& action) { action.CCreatureAction_JackScream::~CCreatureAction_JackScream(); }   // Fidelity: scaffolding, not retail; unused: with it the compiler expands the implicit destructor in the deleting destructor, as Fable.exe has it
}
