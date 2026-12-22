// NGraphicAppearance::CTCGraphicAppearanceSprite::IsAppearanceSentEveryRenderFrame() -- a sprite is sent every frame
// Leaf: ?IsAppearanceSentEveryRenderFrame@CTCGraphicAppearanceSprite@NGraphicAppearance@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0077C7D0.
// Name: slot 4 of the component vftable 0x0126AE78 (RTTI, base at +0x0C); both PDBs.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCESPRITE_PASS22
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCESPRITE_ISSENTEVERYFRAME
#include "engine/NGraphicAppearance_CTCGraphicAppearanceSprite.h"

bool NGraphicAppearance::CTCGraphicAppearanceSprite::IsAppearanceSentEveryRenderFrame()
{
    return true;
}
