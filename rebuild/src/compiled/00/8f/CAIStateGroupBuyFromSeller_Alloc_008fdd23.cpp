// CAIStateGroup_BuyFromSeller::Alloc() -- the AI state-group factory: new CAIStateGroup_BuyFromSeller (operator new 0x00BFEA1A, 0x18 bytes), then a tail jump to the out-of-line default constructor 0x00919A40 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_BuyFromSeller@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x008FDD23, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_BuyFromSeller@@SIPAVCAIStateGroupBase@@XZ; push 0x18 = sizeof(CAIStateGroup_BuyFromSeller) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_BuyFromSeller@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00919A40.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BUY_FROM_SELLER_UPDATE_PASS30
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_BUYFROMSELLER_ALLOC_DECLS
#include "engine/CAIStateGroup_BuyFromSeller.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_BuyFromSeller::Alloc()
{
    return new CAIStateGroup_BuyFromSeller;
}