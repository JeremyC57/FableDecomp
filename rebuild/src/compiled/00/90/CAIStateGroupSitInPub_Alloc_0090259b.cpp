// CAIStateGroup_SitInPub::Alloc() -- the AI state-group factory: new CAIStateGroup_SitInPub (operator new 0x00BFEA1A, 0x3c bytes), then a tail jump to the out-of-line default constructor 0x009001F2 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_SitInPub@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0090259B, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_SitInPub@@SIPAVCAIStateGroupBase@@XZ; push 0x3c = sizeof(CAIStateGroup_SitInPub) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_SitInPub@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x009001F2.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_SITINPUB
#include "engine/CAIStateGroup_SitInPub.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_SitInPub::Alloc()
{
    return new CAIStateGroup_SitInPub;
}