// CCreatureAction_SitDown::Clone() const -- `return new CCreatureAction_SitDown(*this);` with the implicit copy constructor inline: the CCreatureActionBase copy, the own vtable store, then the PSitMode member's out-of-line copy constructor; null when the allocation fails
// Leaf: ?Clone@CCreatureAction_SitDown@@UBEPAVCCreatureActionBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008AE2A0, 65 bytes (+ int3 padding to 80), thiscall, plain `ret`, returns the copy.
// Identity (proven): CCreatureAction_SitDown::Clone() const (Ego_r.pdb ?Clone@CCreatureAction_SitDown@@UBEPAVCCreatureActionBase@@XZ); evidence: it is
//   slot 11 of the CCreatureAction_SitDown vtable 0x012781FC (RTTI .?AVCCreatureAction_SitDown@@), the same vtable it stores into the 0xB0-byte copy.
// Label: the manifest's "CCreatureAction_SitDown::Clone" is propagated across byte-identical bodies (family J017: six creature-action Clone
//   bodies with one out-of-line member copy; retail has no identical-code folding, so each address is one class's Clone).
// Callees: operator new(unsigned int) (import thunk 0x00BFEA1A), CCreatureActionBase::CCreatureActionBase(const CCreatureActionBase&) 0x0062EBC0
//   (??0CCreatureActionBase@@QAE@ABV0@@Z, catalog-bound and in Ego_r.pdb), CCountedPointer<NCreatureMode::CModeSitBase>::CCountedPointer(const CCountedPointer&) 0x008AA6A0 (??0?$CCountedPointer@VCModeSitBase@NCreatureMode@@@@QAE@ABV0@@Z, unbound in the catalog; FableWin.pdb spelling).
// Layout: retail CCreatureActionBase is 0xA8 bytes (12-byte STLport containers; Ego_r.pdb 0xB4), so PSitMode (Ego_r.pdb's only own
//   member, CCountedPointer<NCreatureMode::CModeSitBase>) sits at +0xA8 and the class is 0xB0 bytes. Local model: the generated engine headers for these
//   classes carry the Ego_r (Dinkumware) layout and a data-member vptr, which cannot give the retail offsets or a vtable store.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's 81 slots.
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_COPY_DECL_ONLY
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
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CCREATUREACTION_SITDOWN
#define FABLE_RETAIL_CCREATUREACTION_SITDOWN_IMPLICIT_DTOR
#define FABLE_RETAIL_VT_CCREATUREACTION_SITDOWN
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_SitDown.h"

CCreatureActionBase* CCreatureAction_SitDown::Clone() const
{
    return new CCreatureAction_SitDown(*this);
}
namespace {
void DestroyAction(CCreatureAction_SitDown& action) { action.CCreatureAction_SitDown::~CCreatureAction_SitDown(); }   // unused: with it the compiler expands the implicit destructor in the deleting destructor, as Fable.exe has it
}
