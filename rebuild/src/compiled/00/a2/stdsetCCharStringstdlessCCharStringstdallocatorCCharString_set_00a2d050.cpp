// CMeshBankStateBlock::CAnimationStateBlock::CAnimationStateBlock() -- the empty set of excluded bones
// Leaf: ??0CAnimationStateBlock@CMeshBankStateBlock@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A2D050, 54 bytes, thiscall, returns this; no caller and no stored address in Fable.exe.
// Name: FableWin.pdb, written by the compiler there and here. The one member is std::set<CCharString> ExcludedBones, so the bytes are those of the constructor of that set 0x004AD460,
//   whose name this address had before. The destructor of the block is 0x00A2D090. Callee: malloc 0x00BFEA0E.
#define FABLE_RETAIL_CMESHBANKSTATEBLOCK
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CMeshBankStateBlock.h"
namespace {
// Fidelity: scaffolding, not retail. Its use makes the compiler write the constructor; internal to this unit, never called.
void MakeBlock(void* place) { new (place) CMeshBankStateBlock::CAnimationStateBlock; }
void (*const MakeBlockUse)(void*) = &MakeBlock;
}
