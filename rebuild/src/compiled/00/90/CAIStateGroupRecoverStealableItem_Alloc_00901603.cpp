// CAIStateGroup_RecoverStealableItem::Alloc() -- the AI state-group factory: new CAIStateGroup_RecoverStealableItem (operator new 0x00BFEA1A, 0x40 bytes), then a tail jump to the out-of-line default constructor 0x009015B9 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_RecoverStealableItem@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00901603, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_RecoverStealableItem@@SIPAVCAIStateGroupBase@@XZ; push 0x40 = sizeof(CAIStateGroup_RecoverStealableItem) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_RecoverStealableItem@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x009015B9.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_RECOVERSTEALABLEITEM
#define FABLE_RETAIL_CAISTATEGROUP_RECOVERSTEALABLEITEM_UPDATE
#define FABLE_RETAIL_CAISTATEGROUP_RECOVERSTEALABLEITEM_ALLOC_DECLS
#include "engine/CAIStateGroup_RecoverStealableItem.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_RecoverStealableItem::Alloc()
{
    return new CAIStateGroup_RecoverStealableItem;
}