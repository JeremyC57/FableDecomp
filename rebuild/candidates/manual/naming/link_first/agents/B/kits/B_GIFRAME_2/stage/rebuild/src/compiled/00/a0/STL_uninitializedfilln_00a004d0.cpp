// std::__uninitialized_fill_n<CGraphicInfoFrame*, unsigned int, CGraphicInfoFrame>(first, n, x, const __false_type&) -- STLport 4.6 _uninitialized.h: copy-construct n frames from x into raw storage and return the end
// Leaf: ??$__uninitialized_fill_n@PAVCGraphicInfoFrame@@IV1@@std@@YIPAVCGraphicInfoFrame@@PAV1@IABV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A004D0, 69 bytes, __fastcall (first ecx, n edx), ret 8. RELOCATION_MATCH. Callers vector<CGraphicInfoFrame>::_M_insert_overflow 0x00A00C80 / ::_M_fill_insert 0x00A00F50.
// Identity: STLport 4.6 explicit instantiation on engine/CGraphicInfoFrame.h (Ego_r.pdb layout, STATICBLOCKS_TEXTURE_HELPERS branch) + stlport/fable_containers.h, spelt as its callers bind it (reloc_bindings); every shared pick-any COMDAT comdat_cmp IDENTICAL to each caller (B_GIFRAME_1).
#define FABLE_RETAIL_GROUP_REMAP_PASS29
#include "rebuild_abi.h"
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"
#include "engine/CGraphicInfoFrame.h"
// Fidelity: scaffolding, not retail. Inline-order harness (R-B2-4, under the owner's 2026-12-19 DEFDTOR emission-harness form): a
// non-inline function that copies and destroys a frame ahead of the instantiation, so VC7.1 expands the compiler-generated
// ~CGraphicInfoFrame (Ego_r / FableWin compgen=1) with its CIVCountedPointer release inside the generated
// ??_GCGraphicInfoFrame@@UAEPAXI@Z, as retail 0x00A009A0 does; without it this object's copy calls the member destructor out of line.
void DestroyGraphicInfoFrameCopy_00A004D0(const CGraphicInfoFrame& frame)
{
    CGraphicInfoFrame copy(frame);
}
template CGraphicInfoFrame * FABLE_FASTCALL std::__uninitialized_fill_n<CGraphicInfoFrame *, unsigned int, CGraphicInfoFrame>(CGraphicInfoFrame *, unsigned int, CGraphicInfoFrame const &, std::__false_type const &);
