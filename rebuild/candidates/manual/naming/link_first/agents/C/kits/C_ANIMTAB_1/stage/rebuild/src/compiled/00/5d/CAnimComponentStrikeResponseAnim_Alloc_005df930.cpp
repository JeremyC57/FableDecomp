// Leaf: ?Alloc@CAnimComponentStrikeResponseAnim@@UBEPAVCAnimComponentBase@@XZ
// CAnimComponentStrikeResponseAnim::Alloc() -- virtual factory: a fresh default-constructed component (ref count 1), or null when the allocation fails
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005DF930, vtable slot 4 of CAnimComponentStrikeResponseAnim (0x01255828).
// Callees: operator new @ 0x00BFEA1A (returns null on failure: the `test eax,eax` is the `new`
// expression's own null guard around the inlined constructor chain).
// Shape: `return new CAnimComponentStrikeResponseAnim;` (0xc bytes). The ref-count store (1 at +4) precedes the
// derived vtable store because it belongs to the root base CIVCountedPointeeBase, whose own vtable
// store is dead and dropped; the intermediate CAnimComponentBase adds only virtuals.
// Member from engine/CAnimComponentStrikeResponseAnim.h (PDB name); CCharString::CCharString() @ 0x0099E4B0.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_CANIMCOMPONENTSTRIKERESPONSEANIM_CTOR_BODY
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CAnimComponentStrikeResponseAnim.h"

CAnimComponentBase* CAnimComponentStrikeResponseAnim::Alloc() const
{
    return new CAnimComponentStrikeResponseAnim;
}
