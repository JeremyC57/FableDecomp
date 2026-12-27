// CCreatureAction_SitDown::CCreatureAction_SitDown(CThingCreatureBase&, const CAnimationEntry&, CCountedPointer<CModeSitBase>) -- base CCreatureActionBase(owner, -1.0, 0.0, animation, zeroed CSoundPair, 0, 1), own vtable, the sitting mode kept as a counted pointer
// Leaf: ??0CCreatureAction_SitDown@@QAE@AAVCThingCreatureBase@@ABVCAnimationEntry@@V?$CCountedPointer@VCModeSitBase@NCreatureMode@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008AB9D0, length 123 bytes (+ int3 padding).
// Callees: CCreatureActionBase::CCreatureActionBase(CThingCreatureBase&, float, float, const CAnimationEntry&, const CSoundPair&, long, long) @ 0x00693B30,
// the count block's destroy function (`mov ecx,[edi+8] ; call [edi+4]`), operator delete @ 0x00BFE9BC. Own vtable 0x012781FC.
// Shape: `ret 10h` = owner, animation and the two words of the BY-VALUE counted pointer, which the constructor destroys itself: the member's
// inline copy constructor (add-ref) and the parameter's inline destructor (release) share one null test and are folded into
// `inc ecx ; mov eax,ecx ; dec eax` with both count stores kept (GOTCHAS 24d); the parameter's dead field clears are dropped.
// Layout: PSitMode (CCountedPointer<NCreatureMode::CModeSitBase>) at +0xa8/+0xac (Ego_r.pdb member, 0x0c higher there).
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
#define FABLE_RETAIL_CCREATUREACTION_SITDOWN
#define FABLE_RETAIL_CCREATUREACTION_SITDOWN_RTTI_DECLS
#define FABLE_RETAIL_CCREATUREACTION_SITDOWN_IMPLICIT_DTOR
#define FABLE_RETAIL_VT_CCREATUREACTION_SITDOWN
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_SitDown.h"
CCreatureAction_SitDown::CCreatureAction_SitDown(CThingCreatureBase& creature, const CAnimationEntry& animation, CCountedPointer<NCreatureMode::CModeSitBase> sitMode)
    : CCreatureActionBase(creature, -1.0f, 0.0f, animation, CSoundPair(), 0, 1)
    , PSitMode(sitMode)
{
}

namespace {
void ReferenceDestructor(CCreatureAction_SitDown& action) { action.CCreatureAction_SitDown::~CCreatureAction_SitDown(); }   // Fidelity: scaffolding, not retail; unused: with it the compiler expands the implicit destructor in the deleting destructor, as Fable.exe has it
}
