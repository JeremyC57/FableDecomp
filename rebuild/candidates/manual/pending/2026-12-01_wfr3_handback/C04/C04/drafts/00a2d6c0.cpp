// CMeshBankStateBlock::Set(const CBankStateBlock* other) -- copy another mesh block's state: the plain CStateBlock at +4, the LOD
//   state at +0x14 (CLODStateBlock::operator= 0x00A2CF50) and the animation state's bone set at +0x28 (_Rb_tree::operator= 0x006B9E00)
// Leaf: ?Set@CMeshBankStateBlock@@MAEXPBVCBankStateBlock@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A2D6C0, length 80 bytes. Shape: `this` in esi, the source in edi (advanced to +0x28 for
//   the last call), the state copied as four dwords, `ret 4`.
// wfr3 C04 (u16, 2026-12-01): port onto engine/CMeshBankStateBlock.h (FABLE_RETAIL_CMESHBANKSTATEBLOCK, the opt-in of the landed
//   0x00A25040 CreateCRC): was the row-local CBankStateBlock / CMeshBankStateBlock model with the stand-ins
//   ??4CResourceRef_00a2d6c0@@ (0x00A2CF50) and ??4CTextRecord_00a2d6c0@@ (0x006B9E00). The callees are now the Ego_r.pdb implicit
//   ??4CLODStateBlock@CMeshBankStateBlock@@QAEAAV01@ABV01@@Z (the landed 0x00A2CF50 self) and the bone set's
//   ??4?$_Rb_tree@VCCharString@@...@std@@QAEAAV01@ABV01@@Z (the landed 0x006B9E00 self, reached through the inline
//   CAnimationStateBlock / set assignment).
#define FABLE_RETAIL_CMESHBANKSTATEBLOCK
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_SET
#include "engine/CMeshBankStateBlock.h"

void CMeshBankStateBlock::Set(const CBankStateBlock* block)
{
    const CMeshBankStateBlock* other = (const CMeshBankStateBlock*)block;
    State = other->State;
    LODState = other->LODState;
    AnimationState = other->AnimationState;
}
