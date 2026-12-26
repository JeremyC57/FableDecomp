// CAIStateGroup_SummonerLightningAttack::Alloc() -- the AI state-group factory: new CAIStateGroup_SummonerLightningAttack (operator new 0x00BFEA1A, 0x24 bytes), then a tail jump to the out-of-line default constructor 0x00902D03 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_SummonerLightningAttack@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902EBD, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_SummonerLightningAttack@@SIPAVCAIStateGroupBase@@XZ; push 0x24 = sizeof(CAIStateGroup_SummonerLightningAttack) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_SummonerLightningAttack@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00902D03.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_SUMMONERLIGHTNINGATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_SUMMONERLIGHTNINGATTACK_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_SUMMONERLIGHTNINGATTACK_IMPLICIT_CTOR   // R1
#include "engine/CAIStateGroup_SummonerLightningAttack.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_SummonerLightningAttack::Alloc()
{
    return new CAIStateGroup_SummonerLightningAttack;
}