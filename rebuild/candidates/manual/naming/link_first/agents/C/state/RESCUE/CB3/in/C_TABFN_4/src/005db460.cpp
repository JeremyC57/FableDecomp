// CAnimComponentFollowingOnAnimFilter::Clone() const -- a fresh component from the virtual Alloc, then NextFilter copied
// Leaf: ?Clone@CAnimComponentFollowingOnAnimFilter@@UBEPAVCAnimComponentBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005DB460, thiscall; slot 5 of the class table 0x012557D8.
// Name: Ego_r.pdb and FableWin.pdb. The row was a free function with a made-up name.
// Callee: Alloc, slot 4, through the class table.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_ANIMCOMPONENT
#include "fable_string.h"
#include "engine/CAnimComponentFollowingOnAnimFilter.h"

CAnimComponentBase* CAnimComponentFollowingOnAnimFilter::Clone() const
{
    CAnimComponentFollowingOnAnimFilter* component = (CAnimComponentFollowingOnAnimFilter*)Alloc();
    component->NextFilter = NextFilter;
    return component;
}
