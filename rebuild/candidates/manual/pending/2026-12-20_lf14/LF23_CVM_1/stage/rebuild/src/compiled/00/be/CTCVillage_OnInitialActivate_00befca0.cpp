// public: void __thiscall CVectorMap<struct std::pair<long, long>, class CEngineTextureDecal, class CKeyPairCompareLess<struct std::pair<long, long>, class CEngineTextureDecal>>::Update(void)
// Leaf: ?Update@?$CVectorMap@U?$pair@JJ@std@@VCEngineTextureDecal@@V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BEFCA0; RELOCATION_MATCH.
// Name (PDB name set; NR1 name research, reviewed 2026-12-22): body is the CVectorMap Update shape (if(Dirty) sort of first..last, then Dirty=0 at +0xD); it calls std::sort instance 0x00BEFC20, which fixes T; T from
//   CEngineInternalPrimitiveMorphInfo::InitialiseTextureDecals 0x00BECDE0 (P1). callees 0x00BEFA20 / 0x00BEF920 are mapped (STD) with
//   pair<pair<long,long>,CEngineTextureDecal>; exact spelling is in a PDB name set.
//   Was the stand-in spelling ?OnInitialActivate@@YIXPAVCTCVillage@@@Z.
// Model: the compile context of the landed row 0x00BECDE0 (its preprocessor lines) and one explicit instantiation of the member from engine/CVectorMap.h
//   (LF23 cvmgen2; generated at aef4a587e3). No header is changed.
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_PASS22_STATIC_MESH_RENDER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_UNINIT_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_OWNER_PASS26
#define FABLE_RETAIL_CENGINETEXTUREDECAL_INLINE_GENERATED_COPY_PASS26
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26
#define FABLE_RETAIL_STLP_BLEND_VECTOR_COPY_OWNERS_PASS26
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DECAL_CLEAR_EXPANSION_PASS26
#define FABLE_RETAIL_STLP_DECAL_PAIR_INLINE_PASS26
#define FABLE_RETAIL_STLP_DECAL_CONSTRUCT_INLINE_PASS26
#define FABLE_RETAIL_STLP_DECAL_PUSHBACK_INLINE_PASS26
#define FABLE_RETAIL_CENGINETEXTUREDECAL_ORIGINAL_CTORS_PASS26
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMORPHINFO_DECALS_PASS26
#include "fable_string.h"
#include "engine/CEngineInternalPrimitiveMorphInfo.h"
#include "engine/CEngineTextureDecal_STLHelpers.h"
#include "engine/CVectorMap.h"
template void CVectorMap<std::pair<long, long>, CEngineTextureDecal, CKeyPairCompareLess<std::pair<long, long>, CEngineTextureDecal> >::Update();
