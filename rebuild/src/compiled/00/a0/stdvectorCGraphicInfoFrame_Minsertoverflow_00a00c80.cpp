// std::vector<CGraphicInfoFrame>::_M_insert_overflow(pos, x, const __false_type&, fill_len, atend) -- STLport 4.6 grow path of a graphic's frame vector: allocate size + max(size, fill_len), copy the prefix, construct fill_len copies of x, copy the suffix unless atend, destroy (virtually) and free the old block, adopt the new one
// Leaf: ?_M_insert_overflow@?$vector@VCGraphicInfoFrame@@V?$allocator@VCGraphicInfoFrame@@@std@@@std@@IAEXPAVCGraphicInfoFrame@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A00C80, 272 bytes, thiscall ret 14h. RELOCATION_MATCH. Single caller vector<CGraphicInfoFrame>::_M_fill_insert 0x00A00F50.
// Identity: the header vector<CGraphicInfoFrame>::_M_insert_overflow (stlport/fable_containers.h + engine/CGraphicInfoFrame.h, existing fastcall opt-ins for its __uninitialized_copy 0x00A00750 / __uninitialized_fill_n 0x00A004D0 callees) replacing the row-local CGraphicInfoFrame / CIVCountedPointer / std models; spelling unchanged (B_GIFRAME_2 copy row). Its ??_GCGraphicInfoFrame@@UAEPAXI@Z copy is now IDENTICAL to retail 0x00A009A0 (HEAD called the member destructor out of line).
#define FABLE_RETAIL_GROUP_REMAP_PASS29
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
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
void DestroyGraphicInfoFrameCopy_00A00C80(const CGraphicInfoFrame& frame)
{
    CGraphicInfoFrame copy(frame);
}
template void std::vector<CGraphicInfoFrame>::_M_insert_overflow(CGraphicInfoFrame*, const CGraphicInfoFrame&, const std::__false_type&, unsigned int, bool);
