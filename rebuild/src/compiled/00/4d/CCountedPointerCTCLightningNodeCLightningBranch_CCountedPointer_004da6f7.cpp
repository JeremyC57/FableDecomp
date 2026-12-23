// CCountedPointer<CTCLightningNode::CLightningBranch>::~CCountedPointer() -- the destructor: ReleaseData() (0x004D799A), tail-jumped
// Leaf: ??1?$CCountedPointer@VCLightningBranch@CTCLightningNode@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DA6F7.
// Name: FableWin.pdb 0x01C3FE14 (one PDB name set). The only caller 0x007F2DC0 binds it.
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
template CCountedPointer<CTCLightningNode::CLightningBranch>::~CCountedPointer();
