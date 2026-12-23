// std::vector<CCompositeBlendDesc >::push_back -- STLport 4.6: append x, growing through _M_insert_overflow when full
// Leaf: ?push_back@?$vector@VCCompositeBlendDesc@@V?$allocator@VCCompositeBlendDesc@@@std@@@std@@QAEXABVCCompositeBlendDesc@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006CB010, length 179 bytes (+ int3 padding), thiscall `ret 4`. Callers:
// CTextureMorphs::AddBlend 0x006CA950 (landed; its model declares `void push_back(const CCompositeBlendDesc&); //
// 0x006CB010`) and CEngineInternalPrimitive::RebuildDecals 0x0070A570. The manifest label
// "CCompositeBlendDesc_VectorGrow" is descriptive.
// Callees: CCompositeBlendDesc copy constructor @ 0x005BA48A (out of line, both arms), malloc @ 0x00BFEA0E, STLport
// __uninitialized_copy(first, last, result, const __false_type&) @ 0x006CAC20 (`__fastcall`, landed), free @ 0x00BFEA14.
// Layout: CCompositeBlendDesc (Ego_r.pdb, 16 bytes: TextureIndex, BlendType, DiffuseColour, SpecularColour); STLport
// vector {_M_start, _M_finish, _M_end_of_storage} (12 bytes).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_OWNER_PASS26
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "engine/CCompositeBlendDesc.h"
#include "stlport/fable_containers.h"
template void std::vector<CCompositeBlendDesc >::push_back(const CCompositeBlendDesc&);
