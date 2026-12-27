// CTCCreatureItemLevitationBase::CTCCreatureItemLevitationBase(CThing&) -- the component of a thing: no items
// Leaf: ??0CTCCreatureItemLevitationBase@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DE6B6, 47 bytes, `ret 4`, compiled for size. Class table: 0x0124156C (RTTI .?AVCTCCreatureItemLevitationBase@@).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callee: CTCBase::CTCBase 0x00686800. The deleting destructor is the compiler's own; its row is this source.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCREATUREITEMLEVITATIONBASE_MEMBERS
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY   // called: 0x004AB490
#define FABLE_RETAIL_STLP_LIST_ALLOC_CTOR_FORCEINLINE
#include "fable_compiler.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCBase.h"
#pragma optimize("s", on)
#include "engine/CTCCreatureItemLevitationBase.h"

CTCCreatureItemLevitationBase::CTCCreatureItemLevitationBase(CThing& thing)
    : CTCBase(thing)
    , NumItems(0)
    , LastAddFrame(0)
{
}

namespace {   // Fidelity: scaffolding, not retail (never called): a second use of the destructor, as in the unit of Fable.exe, keeps VC7.1 from expanding it in the deleting destructor
void DestroyLevitation(CTCCreatureItemLevitationBase* levitation) { levitation->CTCCreatureItemLevitationBase::~CTCCreatureItemLevitationBase(); }
}
#pragma optimize("", on)   // the copies of the list templates are the ones of the units compiled for speed (0x004AB470 0x004AC030)
