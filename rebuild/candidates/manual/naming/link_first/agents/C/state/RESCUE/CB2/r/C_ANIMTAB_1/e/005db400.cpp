// CAnimComponentFollowingOnAnim::Clone() const -- a fresh component from the virtual Alloc, then NextAnimName copied
// Leaf: ?Clone@CAnimComponentFollowingOnAnim@@UBEPAVCAnimComponentBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005DB400, thiscall; slot 5 of the class table 0x01255788.
// Name: Ego_r.pdb and FableWin.pdb. The row was a free function with a made-up name.
// Callee: Alloc, slot 4, through the class table.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_ANIMCOMPONENT
#include "fable_string.h"
#include "engine/CAnimComponentFollowingOnAnim.h"

CAnimComponentBase* CAnimComponentFollowingOnAnim::Clone() const
{
    CAnimComponentFollowingOnAnim* component = (CAnimComponentFollowingOnAnim*)Alloc();
    component->NextAnimName = NextAnimName;
    return component;
}
