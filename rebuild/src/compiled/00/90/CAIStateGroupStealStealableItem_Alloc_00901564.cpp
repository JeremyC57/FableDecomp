// CAIStateGroup_StealStealableItem::Alloc() -- the AI state-group factory: new CAIStateGroup_StealStealableItem (operator new 0x00BFEA1A, 0x3c bytes), then a tail jump to the out-of-line default constructor 0x0090151A when the block is not null
// Leaf: ?Alloc@CAIStateGroup_StealStealableItem@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00901564, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_StealStealableItem@@SIPAVCAIStateGroupBase@@XZ; push 0x3c = sizeof(CAIStateGroup_StealStealableItem) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_StealStealableItem@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x0090151A.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_STEALSTEALABLEITEM
#define FABLE_RETAIL_CAISTATEGROUP_STEALSTEALABLEITEM_ALLOC_DECLS
#include "engine/CAIStateGroup_StealStealableItem.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_StealStealableItem::Alloc()
{
    return new CAIStateGroup_StealStealableItem;
}