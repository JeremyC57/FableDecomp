// std::__unguarded_insertion_sort_aux<pair<EHeroMorphType, CTextureMorphEntry>*>(first, last, T*, comp) -- __unguarded_linear_insert 0x00819940 of each pair
// Leaf: ??$__unguarded_insertion_sort_aux@PAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@std@@U12@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@@std@@YIXPAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@0@00V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0081A8B0, 80 bytes, __fastcall, `ret 8`.
// Identity: the landed __final_insertion_sort 0x0081D340 of this pair binds it under this name.
// Form: explicit instantiation of the shared stlport/fable_containers.h template (STLport 4.6) on the pair of CTextureMorphs::Morphs (Ego_r.pdb).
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
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#define FABLE_RETAIL_STLP_UNGUARDED_INSERTION_SORT_AUX_BODY
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
typedef std::pair<EHeroMorphType, CTextureMorphEntry> TElem;
typedef CKeyPairCompareLess<EHeroMorphType, CTextureMorphEntry> TLess;
template void __fastcall std::__unguarded_insertion_sort_aux(TElem*, TElem*, TElem*, TLess);
