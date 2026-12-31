// CMeshBankStateBlock::CAnimationStateBlock::~CAnimationStateBlock() -- the set of excluded bones destroyed (its tree cleared through 0x004ABA70, the header freed)
// Leaf: ??1CAnimationStateBlock@CMeshBankStateBlock@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A2D090, 66 bytes; unreferenced (expanded in ~CMeshBankStateBlock 0x00A2D710).
// Name: FableWin.pdb; compiler-generated there and in Ego_r.pdb. The one member is std::set<CCharString> ExcludedBones, and 0x004ABA70 is that set's _M_erase; the address
//   stands beside the destructor of the sister block CLODStateBlock 0x00A2CFE0.
#define FABLE_RETAIL_CMESHBANKSTATEBLOCK
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CMeshBankStateBlock.h"
namespace {
// Fidelity: scaffolding, not retail. Its use makes the compiler write the destructor; internal to this unit, never called.
void DestroyBlock(CMeshBankStateBlock::CAnimationStateBlock* block) { block->~CAnimationStateBlock(); }
void (*const DestroyBlockUse)(CMeshBankStateBlock::CAnimationStateBlock*) = &DestroyBlock;
}
