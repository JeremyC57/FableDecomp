// std::vector<CCountedPointer<CTCLightningNode::CLightningBranch>>::~vector() -- destroy the elements, free the block
// Leaf: ??1?$vector@V?$CCountedPointer@VCLightningBranch@CTCLightningNode@@@@V?$allocator@V?$CCountedPointer@VCLightningBranch@CTCLightningNode@@@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E40A0, 35 bytes.
// Identity: its only caller ~CTCLightningNode 0x004E769F destroys the member LightningBranches (Ego_r.pdb) with it.
// Form of the landed 0x004DFA35.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CCOUNTEDPOINTER
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#pragma optimize("s", on)

namespace CTCLightningNode { class CLightningBranch; }   // the class scope of the element; only its name is used
template std::vector<CCountedPointer<CTCLightningNode::CLightningBranch> >::~vector();
