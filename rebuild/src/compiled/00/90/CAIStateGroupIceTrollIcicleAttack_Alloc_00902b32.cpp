// CAIStateGroup_IceTrollIcicleAttack::Alloc() -- the AI state-group factory: new CAIStateGroup_IceTrollIcicleAttack (operator new 0x00BFEA1A, 0x1c bytes), then a tail jump to the out-of-line default constructor 0x00901310 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_IceTrollIcicleAttack@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902B32, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_IceTrollIcicleAttack@@SIPAVCAIStateGroupBase@@XZ; push 0x1c = sizeof(CAIStateGroup_IceTrollIcicleAttack) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_IceTrollIcicleAttack@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00901310.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_ICETROLLICICLEATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_ICETROLLICICLEATTACK_ALLOC_DECLS
#include "engine/CAIStateGroup_IceTrollIcicleAttack.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_IceTrollIcicleAttack::Alloc()
{
    return new CAIStateGroup_IceTrollIcicleAttack;
}