// CAIStateGroup_ScorpionKing::Alloc() -- the AI state-group factory: new CAIStateGroup_ScorpionKing (operator new 0x00BFEA1A, 0x40 bytes), then a tail jump to the out-of-line default constructor 0x00903177 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_ScorpionKing@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00903424, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_ScorpionKing@@SIPAVCAIStateGroupBase@@XZ; push 0x40 = sizeof(CAIStateGroup_ScorpionKing) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_ScorpionKing@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00903177.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_SCORPIONKING
#define FABLE_RETAIL_CAISTATEGROUP_SCORPIONKING_ALLOC_DECLS
#include "engine/CAIStateGroup_ScorpionKing.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_ScorpionKing::Alloc()
{
    return new CAIStateGroup_ScorpionKing;
}