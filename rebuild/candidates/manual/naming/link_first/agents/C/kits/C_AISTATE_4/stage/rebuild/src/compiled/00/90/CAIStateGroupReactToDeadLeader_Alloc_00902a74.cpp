// CAIStateGroup_ReactToDeadLeader::Alloc() -- the AI state-group factory: new CAIStateGroup_ReactToDeadLeader (operator new 0x00BFEA1A, 0x20 bytes), then a tail jump to the out-of-line default constructor 0x00900FAC when the block is not null
// Leaf: ?Alloc@CAIStateGroup_ReactToDeadLeader@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902A74, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_ReactToDeadLeader@@SIPAVCAIStateGroupBase@@XZ; push 0x20 = sizeof(CAIStateGroup_ReactToDeadLeader) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_ReactToDeadLeader@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00900FAC.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_REACTTODEADLEADER_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_REACTTODEADLEADER_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_REACTTODEADLEADER_IMPLICIT_CTOR   // R1
#include "engine/CAIStateGroup_ReactToDeadLeader.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_ReactToDeadLeader::Alloc()
{
    return new CAIStateGroup_ReactToDeadLeader;
}