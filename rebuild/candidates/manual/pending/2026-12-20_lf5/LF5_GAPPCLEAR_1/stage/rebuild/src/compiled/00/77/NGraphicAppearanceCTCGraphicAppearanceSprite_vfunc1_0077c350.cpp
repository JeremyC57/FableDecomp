// NGraphicAppearance::CTCGraphicAppearanceSprite::OnAppearanceClear() -- forgets the drawn primitive: PrimHandle (+0x2C) = 0
// Leaf: ?OnAppearanceClear@CTCGraphicAppearanceSprite@NGraphicAppearance@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0077C350: `mov dword ptr [ecx+20h],0 ; ret` (`this` is the CAGraphicAppearanceComponent base at +0x0C, which introduces the slot).
// Name evidence: Ego_r.pdb 0x00785BF0 + FableWin.pdb 0x0263D740 ?OnAppearanceClear@CTCGraphicAppearanceSprite@NGraphicAppearance@@UAEXXZ; retail symbol map tier P1 (cdx). Was the shared made-up stand-in `?Clear@T@@QAEXXZ` (group-1 collision).
// Class: engine/NGraphicAppearance_CTCGraphicAppearanceSprite.h, opt-in FABLE_RETAIL_CTCGRAPHICAPPEARANCESPRITE_ONAPPEARANCECLEAR.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCESPRITE_PASS22
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCESPRITE_ONAPPEARANCECLEAR
#include "engine/NGraphicAppearance_CTCGraphicAppearanceSprite.h"

void NGraphicAppearance::CTCGraphicAppearanceSprite::OnAppearanceClear()
{
    PrimHandle = 0;
}
