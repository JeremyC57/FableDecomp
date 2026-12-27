// CAnimComponentTransitionInTime::Clone() const -- a fresh component from the virtual Alloc, then TransitionInTime copied
// Leaf: ?Clone@CAnimComponentTransitionInTime@@UBEPAVCAnimComponentBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005DB200, thiscall; slot 5 of the class table 0x01255670.
// Name: Ego_r.pdb and FableWin.pdb. The row was a free function with a made-up name.
// Callee: Alloc, slot 4, through the class table.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_ANIMCOMPONENT
#include "fable_string.h"
#include "engine/CAnimComponentTransitionInTime.h"

CAnimComponentBase* CAnimComponentTransitionInTime::Clone() const
{
    CAnimComponentTransitionInTime* component = (CAnimComponentTransitionInTime*)Alloc();
    component->TransitionInTime = TransitionInTime;
    return component;
}
