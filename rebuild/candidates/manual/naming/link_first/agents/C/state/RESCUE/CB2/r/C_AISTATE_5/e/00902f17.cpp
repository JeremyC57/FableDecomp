// CAIStateGroup_SummonerCharge::Alloc() -- the AI state-group factory: new CAIStateGroup_SummonerCharge (operator new 0x00BFEA1A, 0x24 bytes), then a tail jump to the out-of-line default constructor 0x00902D2F when the block is not null
// Leaf: ?Alloc@CAIStateGroup_SummonerCharge@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902F17, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_SummonerCharge@@SIPAVCAIStateGroupBase@@XZ; push 0x24 = sizeof(CAIStateGroup_SummonerCharge) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_SummonerCharge@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00902D2F.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_SUMMONERCHARGE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_SUMMONERCHARGE_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_SUMMONERCHARGE_IMPLICIT_CTOR   // R1
#include "engine/CAIStateGroup_SummonerCharge.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_SummonerCharge::Alloc()
{
    return new CAIStateGroup_SummonerCharge;
}