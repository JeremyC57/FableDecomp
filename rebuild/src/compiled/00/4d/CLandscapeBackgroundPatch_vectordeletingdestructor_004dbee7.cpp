// CCountedPointer<CTCLightningNode::CLightningBranch>::`scalar deleting destructor'(unsigned int flags) -- runs the destructor (inline: it calls ReleaseData 0x004D799A), frees `this` with operator delete 0x00BFE9BC when bit 0 of the flags is set, returns `this`
// Leaf: ??_G?$CCountedPointer@VCLightningBranch@CTCLightningNode@@@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DBEE7.
// Name: one PDB name set (FableWin.pdb); the class is the one of the shared header.
#pragma optimize("s", on)
void operator delete(void* p);
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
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
typedef CCountedPointer<CTCLightningNode::CLightningBranch> PLightningBranch;
// Fidelity: scaffolding, not retail; never called, its `delete` makes the compiler write the deleting destructor.
namespace {
void DeleteOne_004dbee7(PLightningBranch* p) { delete p; }
}
