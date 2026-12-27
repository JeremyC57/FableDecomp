// CAIStateGroup_MinionReactToCorpse::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionReactToCorpse (operator new 0x00BFEA1A, 0x1c bytes), then a tail jump to the out-of-line default constructor 0x008FF09A when the block is not null
// Leaf: ?Alloc@CAIStateGroup_MinionReactToCorpse@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009020E0, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionReactToCorpse@@SIPAVCAIStateGroupBase@@XZ; push 0x1c = sizeof(CAIStateGroup_MinionReactToCorpse) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_MinionReactToCorpse@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FF09A.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOCORPSE_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOCORPSE_IMPLICIT_CTOR   // R1
#include "engine/CAIStateGroup_MinionReactToCorpse.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionReactToCorpse::Alloc()
{
    return new CAIStateGroup_MinionReactToCorpse;
}