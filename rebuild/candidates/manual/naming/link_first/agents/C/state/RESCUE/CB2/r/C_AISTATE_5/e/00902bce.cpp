// CAIStateGroup_CarryCrateAndFollow::Alloc() -- the AI state-group factory: new CAIStateGroup_CarryCrateAndFollow (operator new 0x00BFEA1A, 0x38 bytes), then a tail jump to the out-of-line default constructor 0x00901658 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_CarryCrateAndFollow@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902BCE, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_CarryCrateAndFollow@@SIPAVCAIStateGroupBase@@XZ; push 0x38 = sizeof(CAIStateGroup_CarryCrateAndFollow) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_CarryCrateAndFollow@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00901658.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_CARRYCRATEANDFOLLOW
#define FABLE_RETAIL_CARRYCRATE_UPDATE_PASS29
#define FABLE_RETAIL_CAISTATEGROUP_CARRYCRATEANDFOLLOW_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_CARRYCRATEANDFOLLOW_IMPLICIT_CTOR   // R1
#include "engine/CAIStateGroup_CarryCrateAndFollow.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_CarryCrateAndFollow::Alloc()
{
    return new CAIStateGroup_CarryCrateAndFollow;
}