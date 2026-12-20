// NGraphicAppearance::CTCGraphicAppearanceAnimatedMesh::OnAppearanceClear() -- forgets the drawn primitive: PrimHandle (+0x10) = 0
// Leaf: ?OnAppearanceClear@CTCGraphicAppearanceAnimatedMesh@NGraphicAppearance@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0077B240: `mov dword ptr [ecx+4],0 ; ret` (`this` is the CAGraphicAppearanceComponent base at +0x0C, which introduces the slot).
// Name evidence: Ego_r.pdb 0x00784AF0 + FableWin.pdb 0x0263AB20 ?OnAppearanceClear@CTCGraphicAppearanceAnimatedMesh@NGraphicAppearance@@UAEXXZ; retail symbol map tier P1 (cdx). Was the shared made-up stand-in `?Clear@T@@QAEXXZ` (group-1 collision).
// Class: engine/NGraphicAppearance_CTCGraphicAppearanceAnimatedMesh.h (declares it).
#define FABLE_RETAIL_CTCBASE
#include "engine/NGraphicAppearance_CTCGraphicAppearanceAnimatedMesh.h"

void NGraphicAppearance::CTCGraphicAppearanceAnimatedMesh::OnAppearanceClear()
{
    PrimHandle = 0;
}
