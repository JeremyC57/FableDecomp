// std::sort over the pairs of CVectorMap<EHeroMorphType, CParticleMorphs::CEntry > -- STLport 4.6: __introsort_loop, then the final insertion sort
// Leaf: ??$sort@PAU?$pair@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@std@@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@@@std@@YIXPAU?$pair@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@0@0V?$CKeyPairCompareLess@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0081E090, 83 bytes, __fastcall.
// Name: STLport 4.6; descriptive, no PDB lists it: the PDB builds use another STL. CParticleMorphs::TransferBinaryIn 0x0081B510 sorts its map with it (CTextureMorphs::TransferBinaryIn 0x0081B300 calls the same address).
// Callees: __introsort_loop 0x0081DC80, __final_insertion_sort 0x0081D3A0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_OUTOFLINE_CONVERSION
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPH_CTORS
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET_ADDTEXTUREMORPH_PASS26
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CRGBCOLOUR_CURSOR_COPY_INLINE_PASS22
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_OWNER_PASS26
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#define FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_OUTOFLINE
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
#include "engine/CVectorMap.h"
template void __fastcall std::sort<std::pair<EHeroMorphType, CParticleMorphs::CEntry >*, CKeyPairCompareLess<EHeroMorphType, CParticleMorphs::CEntry > >(std::pair<EHeroMorphType, CParticleMorphs::CEntry >*, std::pair<EHeroMorphType, CParticleMorphs::CEntry >*, CKeyPairCompareLess<EHeroMorphType, CParticleMorphs::CEntry >);
