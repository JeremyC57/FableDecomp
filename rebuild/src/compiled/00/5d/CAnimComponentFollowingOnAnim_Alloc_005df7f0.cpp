// Leaf: ?Alloc@CAnimComponentFollowingOnAnim@@UBEPAVCAnimComponentBase@@XZ
// CAnimComponentFollowingOnAnim::Alloc() -- virtual factory: a fresh default-constructed component (ref count 1), or null when the allocation fails
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005DF7F0, vtable slot 4 of CAnimComponentFollowingOnAnim (0x01255788).
// Callees: operator new @ 0x00BFEA1A (returns null on failure: the `test eax,eax` is the `new`
// expression's own null guard around the inlined constructor chain).
// Shape: `return new CAnimComponentFollowingOnAnim;` (0xc bytes). The ref-count store (1 at +4) precedes the
// derived vtable store because it belongs to the root base CIVCountedPointeeBase, whose own vtable
// store is dead and dropped; the intermediate CAnimComponentBase adds only virtuals.
// Member from engine/CAnimComponentFollowingOnAnim.h (PDB name); the -1 store after the vtable is the
// CDefString member default constructor.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_ANIMCOMPONENT
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CAnimComponentFollowingOnAnim.h"

CAnimComponentBase* CAnimComponentFollowingOnAnim::Alloc() const
{
    return new CAnimComponentFollowingOnAnim;
}
