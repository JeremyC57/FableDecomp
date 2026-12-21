// std::__copy<CGraphicInfoFrame*, CGraphicInfoFrame*, int>(first, last, result, const random_access_iterator_tag&, int*) -- STLport 4.6 _algobase.h: assign [first, last) forwards onto result and return the end
// Leaf: ??$__copy@PAVCGraphicInfoFrame@@PAV1@H@std@@YIPAVCGraphicInfoFrame@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A00B20, 112 bytes, __fastcall (first ecx, last edx), ret 0Ch. MATCH. Caller vector<CGraphicInfoFrame>::erase 0x00A00ED0 (ported in this kit). Assignment through FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN (existing opt-in).
// Identity: STLport 4.6 explicit instantiation on engine/CGraphicInfoFrame.h (Ego_r.pdb layout, STATICBLOCKS_TEXTURE_HELPERS branch) + stlport/fable_containers.h, spelt as its callers bind it (reloc_bindings); every shared pick-any COMDAT comdat_cmp IDENTICAL to each caller (B_GIFRAME_1).
#include "rebuild_abi.h"
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"
#include "engine/CGraphicInfoFrame.h"
template CGraphicInfoFrame * FABLE_FASTCALL std::__copy<CGraphicInfoFrame *, CGraphicInfoFrame *, int>(CGraphicInfoFrame *, CGraphicInfoFrame *, CGraphicInfoFrame *, std::random_access_iterator_tag const &, int *);
