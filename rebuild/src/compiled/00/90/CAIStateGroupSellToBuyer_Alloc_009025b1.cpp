// CAIStateGroup_SellToBuyer::Alloc() -- the AI state-group factory: new CAIStateGroup_SellToBuyer (operator new 0x00BFEA1A, 0x1c bytes), then a tail jump to the out-of-line default constructor 0x009002A5 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_SellToBuyer@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009025B1, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_SellToBuyer@@SIPAVCAIStateGroupBase@@XZ; push 0x1c = sizeof(CAIStateGroup_SellToBuyer) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_SellToBuyer@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x009002A5.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_SELLTOBUYER_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_SELLTOBUYER_IMPLICIT_CTOR   // R1
#include "engine/CAIStateGroup_SellToBuyer.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_SellToBuyer::Alloc()
{
    return new CAIStateGroup_SellToBuyer;
}