// CAIStateGroup_SeekScriptTarget::Alloc() -- the AI state-group factory: new CAIStateGroup_SeekScriptTarget (operator new 0x00BFEA1A, 0x1c bytes), then a tail jump to the out-of-line default constructor 0x008FF53A when the block is not null
// Leaf: ?Alloc@CAIStateGroup_SeekScriptTarget@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009022D6, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_SeekScriptTarget@@SIPAVCAIStateGroupBase@@XZ; push 0x1c = sizeof(CAIStateGroup_SeekScriptTarget) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_SeekScriptTarget@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FF53A.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_SEEKSCRIPTTARGET
#define FABLE_RETAIL_CAISTATEGROUP_SEEKSCRIPTTARGET_ALLOC_DECLS
#include "engine/CAIStateGroup_SeekScriptTarget.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_SeekScriptTarget::Alloc()
{
    return new CAIStateGroup_SeekScriptTarget;
}