// public: void * __thiscall CCountedPointer<CTCLightningNode::CLightningBranch>::`scalar deleting dtor'(unsigned int)
// Leaf: ??_G?$CCountedPointer@VCLightningBranch@CTCLightningNode@@@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DBEE7.
// Name: as in the PDB name sets; the class is the one of the shared header.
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
void DeleteOne_004dbee7(PLightningBranch* p) { delete p; }   // forces the deleting destructor into the object; not part of the retail body
