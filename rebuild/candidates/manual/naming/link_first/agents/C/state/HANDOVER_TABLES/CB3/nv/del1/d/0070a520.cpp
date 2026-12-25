// CTCTextureDecal::CTCTextureDecal(CThing&) -- CTCBase(thing), own vtable, an empty decal list (STLport sentinel node malloc'd and self-linked), an empty engine-decal vector, the next allocation entry id 1, not dirty
// Leaf: ??0CTCTextureDecal@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase_Calls (which bound ??0CTCBase_Calls@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCTextureDecal@@QAE@AAVCThing@@@Z).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0070A520, length 69 bytes (+ int3 padding).
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800 (the manifest label "CEngineSubPrimitive2DClockSprite"
// is propagated), malloc @ 0x00BFEA0E (the 0x20-byte list node). Vtable 0x01264FAC = CTCTextureDecal
// (rtti-vtables.tsv): the chunk label "CTCCreatureFlyOnSpline::CTCCreatureFlyOnSpline" is propagated.
// Layout (retail, below the PDB): Decals +0xc is a 4-byte STLport list (just the sentinel node pointer;
// the PDB list is 12 bytes), EngineDecals +0x10 a 12-byte vector, CurrentAllocEntryID +0x1c, Dirty +0x20.
// Shape: the list's inline constructor zeroes the node pointer, allocates the sentinel, links it to
// itself and then stores it (STLport _List_base); the vector is a member object with an inline
// constructor; the zeroes share ebx; malloc's `add esp,4` is delayed past the member stores.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE // ~_List_base 0x0070A7F0 stays a call in the destructor
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE           // ~vector is 0x007099E0
#define FABLE_RETAIL_CTCTEXTUREDECAL
#define FABLE_RETAIL_CTCTEXTUREDECAL_CTOR
class CThing;
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CEngineTextureDecal.h"
#include "engine/CTCTextureDecal.h"

CTCTextureDecal::CTCTextureDecal(CThing& thing)
    : CTCBase(thing)
    , Decals()
    , EngineDecals()
    , CurrentAllocEntryID(1)
    , Dirty(false)
{
}
