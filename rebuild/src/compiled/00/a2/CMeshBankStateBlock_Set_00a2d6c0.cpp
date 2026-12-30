// CMeshBankStateBlock::Set(const CBankStateBlock* block) -- copy another block's state: the plain state at +0x04, the LOD state at +0x14 (0x00A2CF50) and the animation state's bone set at +0x28 (0x006B9E00)
// Leaf: ?Set@CMeshBankStateBlock@@MAEXPBVCBankStateBlock@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A2D6C0, length 80 bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_CMESHBANKSTATEBLOCK
#define FABLE_RETAIL_CMESHBANKSTATEBLOCK_CLODSTATEBLOCK_ASSIGN_ONE
#include "engine/CMeshBankStateBlock.h"

void CMeshBankStateBlock::Set(const CBankStateBlock* block)
{
    const CMeshBankStateBlock* other = static_cast<const CMeshBankStateBlock*>(block);
    State = other->State;
    LODState = other->LODState;
    AnimationState = other->AnimationState;
}
