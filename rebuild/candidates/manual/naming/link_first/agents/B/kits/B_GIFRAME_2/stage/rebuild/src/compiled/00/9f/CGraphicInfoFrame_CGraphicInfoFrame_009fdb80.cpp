// CGraphicInfoFrame::CGraphicInfoFrame() -- default constructor: CBaseClass(), the CGraphicInfoFrame vftable, Data's null CIVCountedPointer (FrameNum / SmallMipmapLevel / GraphicInfo left as they are)
// Leaf: ??0CGraphicInfoFrame@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009FDB80, 25 bytes: push esi ; mov esi,ecx ; call CBaseClass::CBaseClass 0x0099A2D0 ;
//   mov [esi],offset ??_7CGraphicInfoFrame@@6B@ (0x0129C878) ; mov [esi+8],0 ; mov eax,esi ; pop esi ; ret. RELOCATION_MATCH.
// Name: Ego_r.pdb / FableWin.pdb ??0CGraphicInfoFrame@@QAE@XZ. Class: engine/CGraphicInfoFrame.h (Ego_r.pdb layout, STATICBLOCKS_TEXTURE_HELPERS
//   branch) through the new declaration-only opt-in FABLE_RETAIL_CGRAPHICINFOFRAME_CTOR_DECL; replaces the HEAD placeholder model (pad +
//   SZeroed), whose generated ??_GCGraphicInfoFrame@@UAEPAXI@Z had no member release (a differing copy of the same spelling). The
//   destructor stays compiler-generated (Ego_r / FableWin compgen=1). B_GIFRAME_1 copy row (spelling unchanged).
#include "rebuild_abi.h"
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CGRAPHICINFOFRAME_CTOR_DECL
#include "engine/CGraphicInfoFrame.h"

// Fidelity: scaffolding, not retail. Inline-order harness (R-B2-4, under the owner's 2026-12-19 DEFDTOR emission-harness form): a
// non-inline function that copies and destroys a frame ahead of the constructor, so VC7.1 expands the compiler-generated
// ~CGraphicInfoFrame with its CIVCountedPointer release inside the generated ??_GCGraphicInfoFrame@@UAEPAXI@Z, as retail 0x00A009A0 does.
void DestroyGraphicInfoFrameCopy_009FDB80(const CGraphicInfoFrame& frame)
{
    CGraphicInfoFrame copy(frame);
}

CGraphicInfoFrame::CGraphicInfoFrame()
{
}
