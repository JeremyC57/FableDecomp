// CAIStateGroup_SitRoundCampfire::Alloc() -- the AI state-group factory: new CAIStateGroup_SitRoundCampfire (operator new 0x00BFEA1A, 0x28 bytes), then a tail jump to the out-of-line default constructor 0x008FF38B when the block is not null
// Leaf: ?Alloc@CAIStateGroup_SitRoundCampfire@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0090221D, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_SitRoundCampfire@@SIPAVCAIStateGroupBase@@XZ; push 0x28 = sizeof(CAIStateGroup_SitRoundCampfire) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_SitRoundCampfire@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FF38B.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_SITROUNDCAMPFIRE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_SITROUNDCAMPFIRE_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_SITROUNDCAMPFIRE_IMPLICIT_CTOR   // R1
#include "engine/CAIStateGroup_SitRoundCampfire.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_SitRoundCampfire::Alloc()
{
    return new CAIStateGroup_SitRoundCampfire;
}