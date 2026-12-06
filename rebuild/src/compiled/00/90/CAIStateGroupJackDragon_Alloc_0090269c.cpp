// CAIStateGroup_JackDragon::Alloc() -- the AI state-group factory: new CAIStateGroup_JackDragon (operator new 0x00BFEA1A, 0x140 bytes), then a tail jump to the out-of-line default constructor 0x00900647 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_JackDragon@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0090269C, 25 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_JackDragon@@SIPAVCAIStateGroupBase@@XZ; push 0x140 = sizeof(CAIStateGroup_JackDragon) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_JackDragon@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00900647.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON_ALLOC_DECLS
#include "engine/CAIStateGroup_JackDragon.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_JackDragon::Alloc()
{
    return new CAIStateGroup_JackDragon;
}