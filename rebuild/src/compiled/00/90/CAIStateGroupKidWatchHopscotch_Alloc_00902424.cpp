// CAIStateGroup_KidWatchHopscotch::Alloc() -- the AI state-group factory: new CAIStateGroup_KidWatchHopscotch (operator new 0x00BFEA1A, 0x44 bytes), then a tail jump to the out-of-line default constructor 0x008FFBA4 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_KidWatchHopscotch@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902424, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_KidWatchHopscotch@@SIPAVCAIStateGroupBase@@XZ; push 0x44 = sizeof(CAIStateGroup_KidWatchHopscotch) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_KidWatchHopscotch@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FFBA4.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_KIDWATCHHOPSCOTCH_ALLOC_DECLS
#include "engine/CAIStateGroup_KidWatchHopscotch.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_KidWatchHopscotch::Alloc()
{
    return new CAIStateGroup_KidWatchHopscotch;
}