// CAIStateGroup_HoverHornetQueen::Alloc() -- the AI state-group factory: new CAIStateGroup_HoverHornetQueen (operator new 0x00BFEA1A, 0x68 bytes), then a tail jump to the out-of-line default constructor 0x0090310E when the block is not null
// Leaf: ?Alloc@CAIStateGroup_HoverHornetQueen@@SIPAVCAIStateGroupBase@@XZ
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE   // ~vector<CIntelligentPointer<CThing> > is a call of its home 0x004406D0
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00903351, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_HoverHornetQueen@@SIPAVCAIStateGroupBase@@XZ; push 0x68 = sizeof(CAIStateGroup_HoverHornetQueen) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_HoverHornetQueen@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x0090310E.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_HOVERHORNETQUEEN
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUP_HOVERHORNETQUEEN_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_HOVERHORNETQUEEN_IMPLICIT_CTOR   // R1
#define FABLE_RETAIL_CAISTATEGROUP_HOVERMOVEMENTBASE_INLINE_DTOR
#include "engine/CAIStateGroup_HoverHornetQueen.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_HoverHornetQueen::Alloc()
{
    return new CAIStateGroup_HoverHornetQueen;
}