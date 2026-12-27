// CAIStateGroup_WorkHammerAnvil::Alloc() -- the AI state-group factory: new CAIStateGroup_WorkHammerAnvil (operator new 0x00BFEA1A, 0x4c bytes), then a tail jump to the out-of-line default constructor 0x008FFDCE when the block is not null
// Leaf: ?Alloc@CAIStateGroup_WorkHammerAnvil@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009024DA, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_WorkHammerAnvil@@SIPAVCAIStateGroupBase@@XZ; push 0x4c = sizeof(CAIStateGroup_WorkHammerAnvil) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_WorkHammerAnvil@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FFDCE.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_WORKHAMMERANVIL_CLASS
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_WORKHAMMERANVIL_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_WORKHAMMERANVIL_IMPLICIT_CTOR   // R1
#define FABLE_RETAIL_CAISTATEGROUP_WORKHAMMERANVIL_OVERRIDES
#include "engine/CAIStateGroup_WorkHammerAnvil.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_WorkHammerAnvil::Alloc()
{
    return new CAIStateGroup_WorkHammerAnvil;
}