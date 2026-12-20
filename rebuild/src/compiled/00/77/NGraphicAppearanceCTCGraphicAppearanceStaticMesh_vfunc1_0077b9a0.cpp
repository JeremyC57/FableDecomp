// NGraphicAppearance::CTCGraphicAppearanceStaticMesh::OnAppearanceClear() -- forgets the drawn primitive: PrimHandle (+0x10) = 0
// Leaf: ?OnAppearanceClear@CTCGraphicAppearanceStaticMesh@NGraphicAppearance@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0077B9A0: `mov dword ptr [ecx+4],0 ; ret` (`this` is the CAGraphicAppearanceComponent base at +0x0C, which introduces the slot).
// Name evidence: Ego_r.pdb 0x00785310 + FableWin.pdb 0x0263BEF0 ?OnAppearanceClear@CTCGraphicAppearanceStaticMesh@NGraphicAppearance@@UAEXXZ; retail symbol map tier P1 (cdx). Was the shared made-up stand-in `?Clear@T@@QAEXXZ` (group-1 collision).
// Class: engine/NGraphicAppearance_CTCGraphicAppearanceStaticMesh.h (declares it).
#define FABLE_RETAIL_CTCBASE
#include "engine/NGraphicAppearance_CTCGraphicAppearanceStaticMesh.h"

void NGraphicAppearance::CTCGraphicAppearanceStaticMesh::OnAppearanceClear()
{
    PrimHandle = 0;
}
