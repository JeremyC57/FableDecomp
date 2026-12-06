// CAIStateGroup_Thunder::Alloc() -- the AI state-group factory: new CAIStateGroup_Thunder (operator new 0x00BFEA1A, 0x2c bytes), then a tail jump to the out-of-line default constructor 0x009018B8 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_Thunder@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902C3F, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_Thunder@@SIPAVCAIStateGroupBase@@XZ; push 0x2c = sizeof(CAIStateGroup_Thunder) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_Thunder@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x009018B8.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_THUNDER_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_THUNDER_ALLOC_DECLS
#include "engine/CAIStateGroup_Thunder.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_Thunder::Alloc()
{
    return new CAIStateGroup_Thunder;
}