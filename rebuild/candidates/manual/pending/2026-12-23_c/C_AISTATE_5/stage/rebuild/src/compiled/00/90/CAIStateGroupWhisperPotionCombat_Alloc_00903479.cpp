// CAIStateGroup_WhisperPotionCombat::Alloc() -- the AI state-group factory: new CAIStateGroup_WhisperPotionCombat (operator new 0x00BFEA1A, 0x38 bytes), then a tail jump to the out-of-line default constructor 0x009031BA when the block is not null
// Leaf: ?Alloc@CAIStateGroup_WhisperPotionCombat@@SIPAVCAIStateGroupBase@@XZ
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE   // ~vector<CIntelligentPointer<CThing> > is a call of its home 0x004406D0
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00903479, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_WhisperPotionCombat@@SIPAVCAIStateGroupBase@@XZ; push 0x38 = sizeof(CAIStateGroup_WhisperPotionCombat) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_WhisperPotionCombat@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x009031BA.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_PURE_ISCOMBATSTATEGROUP
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_RTTI_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_OVERRIDES
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VSLOTS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_WHISPERPOTIONCOMBAT_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_WHISPERPOTIONCOMBAT_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_WHISPERPOTIONCOMBAT_IMPLICIT_CTOR   // R1
#include "engine/CAIStateGroup_WhisperPotionCombat.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_WhisperPotionCombat::Alloc()
{
    return new CAIStateGroup_WhisperPotionCombat;
}