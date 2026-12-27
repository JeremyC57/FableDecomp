// CAIStateGroup_SeekEnemy::Alloc() -- the AI state-group factory: new CAIStateGroup_SeekEnemy (operator new 0x00BFEA1A, 0x1c bytes), then a tail jump to the out-of-line default constructor 0x008FF4EC when the block is not null
// Leaf: ?Alloc@CAIStateGroup_SeekEnemy@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009022C0, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_SeekEnemy@@SIPAVCAIStateGroupBase@@XZ; push 0x1c = sizeof(CAIStateGroup_SeekEnemy) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_SeekEnemy@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FF4EC.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_SEEKENEMY_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_SEEKENEMY_ALLOC_DECLS
#include "engine/CAIStateGroup_SeekEnemy.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_SeekEnemy::Alloc()
{
    return new CAIStateGroup_SeekEnemy;
}