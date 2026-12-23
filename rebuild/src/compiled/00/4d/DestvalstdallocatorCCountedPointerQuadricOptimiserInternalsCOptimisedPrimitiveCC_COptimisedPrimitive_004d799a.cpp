// CCountedPointer<CTCLightningNode::CLightningBranch>::ReleaseData() -- drop the shared count (at zero the DeleteFunc runs and the block is freed), then zero Data and Info
// Leaf: ?ReleaseData@?$CCountedPointer@VCLightningBranch@CTCLightningNode@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D799A.
// Name: FableWin.pdb 0x01C43B66 (one PDB name set). 0x004DA6F7 = ~CCountedPointer of this type jumps here; the range destructor 0x004DFC27 of the same
//   element is called by vector<CCountedPointer<CLightningBranch> >::_M_insert_overflow 0x007F47F0. Was ~CCountedPointer<CUnprovenPointee_004d799a>.
// Same body + jmp pair as the landed 0x004291DE / 0x00429C53 (CCountedPointer<NUISystem::CComponent>).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCLIGHTNINGNODE_FRAMEUPDATE
#define FABLE_RETAIL_CTCLIGHTNINGNODE_BRANCH_DTOR_DECL
#include "engine/CCountedPointer.h"
#include "engine/CThing.h"
#include "engine/CTCLightningNode.h"
template void CCountedPointer<CTCLightningNode::CLightningBranch>::ReleaseData();
