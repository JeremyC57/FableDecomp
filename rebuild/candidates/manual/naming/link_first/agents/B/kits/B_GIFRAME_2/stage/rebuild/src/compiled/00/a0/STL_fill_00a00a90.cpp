// std::fill<CGraphicInfoFrame*, CGraphicInfoFrame>(first, last, val) -- STLport 4.6 _algobase.h: assign val to every element of [first, last)
// Leaf: ??$fill@PAVCGraphicInfoFrame@@V1@@std@@YIXPAVCGraphicInfoFrame@@0ABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A00A90, 91 bytes, __fastcall (first ecx, last edx), ret 4. MATCH. Caller vector<CGraphicInfoFrame>::_M_fill_insert 0x00A00F50. Assignment through FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN (existing opt-in).
// Identity: STLport 4.6 explicit instantiation on engine/CGraphicInfoFrame.h (Ego_r.pdb layout, STATICBLOCKS_TEXTURE_HELPERS branch) + stlport/fable_containers.h, spelt as its callers bind it (reloc_bindings); every shared pick-any COMDAT comdat_cmp IDENTICAL to each caller (B_GIFRAME_1).
#define FABLE_RETAIL_STLP_FILL_FASTCALL
#include "rebuild_abi.h"
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"
#include "engine/CGraphicInfoFrame.h"
template void FABLE_FASTCALL std::fill<CGraphicInfoFrame *, CGraphicInfoFrame>(CGraphicInfoFrame *, CGraphicInfoFrame *, CGraphicInfoFrame const &);
