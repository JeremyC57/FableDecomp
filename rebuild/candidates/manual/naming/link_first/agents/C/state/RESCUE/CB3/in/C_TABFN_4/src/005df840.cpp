// CAnimComponentSetCreatureMode::Alloc() const -- virtual factory: a new default CAnimComponentSetCreatureMode (reference count 1)
// Leaf: ?Alloc@CAnimComponentSetCreatureMode@@UBEPAVCAnimComponentBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005DF840, 31 bytes, thiscall (this unused); slot 4 of the class table 0x012557B0.
// Name: Ego_r.pdb and FableWin.pdb. The row was a free function with a made-up name.
// Callee: operator new @ 0x00BFEA1A (12 bytes); the constructor is the compiler's, expanded in place.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_ANIMCOMPONENT
#include "fable_string.h"
#include "engine/CAnimComponentSetCreatureMode.h"

CAnimComponentBase* CAnimComponentSetCreatureMode::Alloc() const
{
    return new CAnimComponentSetCreatureMode;
}
