// NGraphicAppearance::CTCGraphicAppearanceReplaceableMesh::OnAppearanceClear() -- forgets the drawn primitive: PrimHandle (+0x18) = 0
// Leaf: ?OnAppearanceClear@CTCGraphicAppearanceReplaceableMesh@NGraphicAppearance@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007A6690: `mov dword ptr [ecx+0Ch],0 ; ret` (`this` is the CAGraphicAppearanceComponent base at +0x0C, which introduces the slot).
// Name evidence: Ego_r.pdb 0x007AB440 + FableWin.pdb 0x026C4420 ?OnAppearanceClear@CTCGraphicAppearanceReplaceableMesh@NGraphicAppearance@@UAEXXZ; retail symbol map tier P1 (cdx). Was the shared made-up stand-in `?Clear@T@@QAEXXZ` (group-1 collision).
// Class: engine/NGraphicAppearance_CTCGraphicAppearanceReplaceableMesh.h, opt-in FABLE_RETAIL_CTCREPLACEABLEMESH_ONAPPEARANCECLEAR.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CREPLACEABLEMESHDEF_PASS22
#define FABLE_RETAIL_CTCREPLACEABLEMESH_PASS22
#define FABLE_RETAIL_CTCREPLACEABLEMESH_ONAPPEARANCECLEAR
#include "engine/NGraphicAppearance_CTCGraphicAppearanceReplaceableMesh.h"

void NGraphicAppearance::CTCGraphicAppearanceReplaceableMesh::OnAppearanceClear()
{
    PrimHandle = 0;
}
