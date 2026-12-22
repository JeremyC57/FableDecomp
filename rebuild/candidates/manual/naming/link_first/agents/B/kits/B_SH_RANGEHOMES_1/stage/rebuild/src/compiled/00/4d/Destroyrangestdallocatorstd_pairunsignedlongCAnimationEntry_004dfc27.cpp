// std::__destroy_aux<CCountedPointer<CTCLightningNode::CLightningBranch>*>(first, last, const __false_type&) -- STLport 4.6 range destructor: destroy each 8-byte counted pointer
// Leaf: ??$__destroy_aux@PAV?$CCountedPointer@VCLightningBranch@CTCLightningNode@@@@@std@@YIXPAV?$CCountedPointer@VCLightningBranch@CTCLightningNode@@@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DFC27, `__fastcall`, `ret 4`; size TU
// Identity: called by the vector's _M_insert_overflow 0x007F47F0; the vector is CTCLightningNode::LightningBranches (Ego_r.pdb).
// Callees: CCountedPointer<CTCLightningNode::CLightningBranch>::ReleaseData 0x004D799A (FableWin.pdb), which the inline destructor calls.
// Form: explicit instantiation of the shared stlport/fable_containers.h template, as the landed 0x004DBE58.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
#include "engine/CThing.h"
#include "engine/CTCLightningNode.h"
typedef CCountedPointer<CTCLightningNode::CLightningBranch> CBranchPointer;

template void __fastcall std::__destroy_aux<CBranchPointer*>(CBranchPointer*, CBranchPointer*, const std::__false_type&);
