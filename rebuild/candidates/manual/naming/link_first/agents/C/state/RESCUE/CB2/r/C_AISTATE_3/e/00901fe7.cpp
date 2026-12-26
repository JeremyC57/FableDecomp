// CAIStateGroup_MinionKidAnnoy::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionKidAnnoy (operator new 0x00BFEA1A, 0x1c bytes), then a tail jump to the out-of-line default constructor 0x008FEED3 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_MinionKidAnnoy@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00901FE7, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionKidAnnoy@@SIPAVCAIStateGroupBase@@XZ; push 0x1c = sizeof(CAIStateGroup_MinionKidAnnoy) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_MinionKidAnnoy@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FEED3.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_MINIONKIDANNOY_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_MINIONKIDANNOY_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_MINIONKIDANNOY_IMPLICIT_CTOR   // R1
#include "engine/CAIStateGroup_MinionKidAnnoy.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionKidAnnoy::Alloc()
{
    return new CAIStateGroup_MinionKidAnnoy;
}