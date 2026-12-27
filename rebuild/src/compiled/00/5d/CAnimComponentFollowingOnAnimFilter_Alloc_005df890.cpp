// Leaf: ?Alloc@CAnimComponentFollowingOnAnimFilter@@UBEPAVCAnimComponentBase@@XZ
// CAnimComponentFollowingOnAnimFilter::Alloc() -- virtual factory: a fresh default-constructed component (ref count 1), or null when the allocation fails
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005DF890, vtable slot 4 of CAnimComponentFollowingOnAnimFilter (0x012557D8).
// Callees: operator new @ 0x00BFEA1A (returns null on failure: the `test eax,eax` is the `new`
// expression's own null guard around the inlined constructor chain).
// Shape: `return new CAnimComponentFollowingOnAnimFilter;` (0xc bytes). The ref-count store (1 at +4) precedes the
// derived vtable store because it belongs to the root base CIVCountedPointeeBase, whose own vtable
// store is dead and dropped; the intermediate CAnimComponentBase adds only virtuals.
// Member from engine/CAnimComponentFollowingOnAnimFilter.h (PDB name); the -1 store after the vtable is
// the CDefString member default constructor.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_ANIMCOMPONENT
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CAnimComponentFollowingOnAnimFilter.h"

CAnimComponentBase* CAnimComponentFollowingOnAnimFilter::Alloc() const
{
    return new CAnimComponentFollowingOnAnimFilter;
}
