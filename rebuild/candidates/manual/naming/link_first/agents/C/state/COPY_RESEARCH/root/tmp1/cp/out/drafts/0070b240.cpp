// protected: void __thiscall std::vector<CEngineTextureDecal, std::allocator<CEngineTextureDecal>>::_M_insert_overflow(CEngineTextureDecal *, CEngineTextureDecal const &, std::__false_type const &, unsigned int, bool)
// Leaf: ?_M_insert_overflow@?$vector@VCEngineTextureDecal@@V?$allocator@VCEngineTextureDecal@@@std@@@std@@IAEXPAVCEngineTextureDecal@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0070B240, length 218 bytes (+ int3 padding). __fastcall (this in ecx), `ret 14h`.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/CEngineTextureDecal.h"
namespace std {
template <> CCompositeBlendDesc* __fastcall __uninitialized_copy(const CCompositeBlendDesc* first, const CCompositeBlendDesc* last, CCompositeBlendDesc* result, const __false_type&);   // 0x005BAF28
template <> vector<CCompositeBlendDesc>::vector(const vector<CCompositeBlendDesc>&);   // 0x005BB346
}
template void std::vector<CEngineTextureDecal, std::allocator<CEngineTextureDecal> >::_M_insert_overflow(CEngineTextureDecal *, CEngineTextureDecal const &, std::__false_type const &, unsigned int, bool);
