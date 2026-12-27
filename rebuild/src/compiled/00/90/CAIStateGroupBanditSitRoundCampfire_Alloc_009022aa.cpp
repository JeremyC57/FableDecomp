// CAIStateGroup_BanditSitRoundCampfire::Alloc() -- the AI state-group factory: new CAIStateGroup_BanditSitRoundCampfire (operator new 0x00BFEA1A, 0x30 bytes), then a tail jump to the out-of-line default constructor 0x008FF4A2 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_BanditSitRoundCampfire@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009022AA, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_BanditSitRoundCampfire@@SIPAVCAIStateGroupBase@@XZ; push 0x30 = sizeof(CAIStateGroup_BanditSitRoundCampfire) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_BanditSitRoundCampfire@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FF4A2.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_BANDITSITROUNDCAMPFIRE_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_BANDITSITROUNDCAMPFIRE_IMPLICIT_CTOR   // R1
#define FABLE_RETAIL_CAISTATEGROUP_BANDITSITROUNDCAMPFIRE_INITIALISE
#define FABLE_RETAIL_CAISTATEGROUP_BANDITSITROUNDCAMPFIRE_INITCREATUREPOSITION
#define FABLE_RETAIL_CAISTATEGROUP_BANDITSITROUNDCAMPFIRE_ISSTILLVALID
#define FABLE_RETAIL_CAISTATEGROUP_BANDITSITROUNDCAMPFIRE_OVERRIDES
#include "engine/CAIStateGroup_BanditSitRoundCampfire.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_BanditSitRoundCampfire::Alloc()
{
    return new CAIStateGroup_BanditSitRoundCampfire;
}