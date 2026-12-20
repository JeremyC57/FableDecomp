// NGraphicAppearance::CTCGraphicAppearanceSprite::GetMeshesUsed(std::vector<CMeshInfo>&) const -- a sprite adds no meshes: empty
// Leaf: ?GetMeshesUsed@CTCGraphicAppearanceSprite@NGraphicAppearance@@UBEXAAV?$vector@VCMeshInfo@NGraphicAppearance@@V?$allocator@VCMeshInfo@NGraphicAppearance@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0077C3D0: `ret 4` (the CAGraphicAppearanceComponent slot, `this` the component base at +0x0C).
// Name evidence: Ego_r.pdb 0x00785C80 + FableWin.pdb 0x0263E0F0 (the spelling above); retail symbol map tier P1 (vt, cdx: the retail
//   vftable of the CAGraphicAppearanceComponent base in CTCGraphicAppearanceSprite). Was the shared made-up stand-in `?Hook@T@@QAEXH@Z`
//   (19 definers: group-1 collision).
// Class: engine/NGraphicAppearance_CTCGraphicAppearanceSprite.h, opt-in FABLE_RETAIL_CTCGRAPHICAPPEARANCESPRITE_GETMESHESUSED.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCESPRITE_PASS22
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCESPRITE_GETMESHESUSED
#include "engine/NGraphicAppearance_CTCGraphicAppearanceSprite.h"

void NGraphicAppearance::CTCGraphicAppearanceSprite::GetMeshesUsed(std::vector<CMeshInfo>&) const
{
}
