// CAIStateGroup_LightHomeCandle::Alloc() -- the AI state-group factory: new CAIStateGroup_LightHomeCandle (operator new 0x00BFEA1A, 0x1c bytes), then a tail jump to the out-of-line default constructor 0x00900008 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_LightHomeCandle@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0090251C, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_LightHomeCandle@@SIPAVCAIStateGroupBase@@XZ; push 0x1c = sizeof(CAIStateGroup_LightHomeCandle) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_LightHomeCandle@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00900008.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_LIGHTHOMECANDLE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_LIGHTHOMECANDLE_ALLOC_DECLS
#include "engine/CAIStateGroup_LightHomeCandle.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_LightHomeCandle::Alloc()
{
    return new CAIStateGroup_LightHomeCandle;
}