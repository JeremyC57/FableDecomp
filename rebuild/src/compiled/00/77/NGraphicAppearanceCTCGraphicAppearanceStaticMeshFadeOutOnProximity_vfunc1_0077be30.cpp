// NGraphicAppearance::CTCGraphicAppearanceStaticMeshFadeOutOnProximity::OnAppearanceClear() -- forgets the drawn primitive: PrimHandle (+0x10) = 0
// Leaf: ?OnAppearanceClear@CTCGraphicAppearanceStaticMeshFadeOutOnProximity@NGraphicAppearance@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0077BE30: `mov dword ptr [ecx+4],0 ; ret` (`this` is the CAGraphicAppearanceComponent base at +0x0C, which introduces the slot).
// Name evidence: Ego_r.pdb 0x00785750 + FableWin.pdb 0x0263C5D0 ?OnAppearanceClear@CTCGraphicAppearanceStaticMeshFadeOutOnProximity@NGraphicAppearance@@UAEXXZ; retail symbol map tier P1 (cdx). Was the shared made-up stand-in `?Clear@T@@QAEXXZ` (group-1 collision).
// Class: engine/NGraphicAppearance_CTCGraphicAppearanceStaticMeshFadeOutOnProximity.h, opt-in FABLE_RETAIL_CTCSMFADE_ONAPPEARANCECLEAR.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSMFADE_PASS22
#define FABLE_RETAIL_CTCSMFADE_ONAPPEARANCECLEAR
#include "engine/NGraphicAppearance_CTCGraphicAppearanceStaticMeshFadeOutOnProximity.h"

void NGraphicAppearance::CTCGraphicAppearanceStaticMeshFadeOutOnProximity::OnAppearanceClear()
{
    PrimHandle = 0;
}
