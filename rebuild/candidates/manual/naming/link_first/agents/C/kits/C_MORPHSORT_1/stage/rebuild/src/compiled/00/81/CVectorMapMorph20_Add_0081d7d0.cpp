// CVectorMap<EHeroMorphType, CTextureMorphEntry>::Insert(const EHeroMorphType& key, const CTextureMorphEntry& value) -- appends the {key, value} pair and marks the map dirty (+0x0D)
// Leaf: ?Insert@?$CVectorMap@W4EHeroMorphType@@VCTextureMorphEntry@@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@@@QAEXABW4EHeroMorphType@@ABVCTextureMorphEntry@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0081D7D0, 77 bytes (+ int3 padding), no caller in the image. Callee: the push_back of the pair vector 0x0081D620.
// Identity: the callee is push_back of vector<pair<EHeroMorphType, CTextureMorphEntry> >; the member is FableWin.pdb 0x027B91B0
//   ?Insert@?$CVectorMap@W4EHeroMorphType@@VCTextureMorphEntry@@..@@QAEXABW4EHeroMorphType@@ABVCTextureMorphEntry@@@Z.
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
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#define FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_OUTOFLINE
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"

template void CVectorMap<EHeroMorphType, CTextureMorphEntry, CKeyPairCompareLess<EHeroMorphType, CTextureMorphEntry> >::Insert(const EHeroMorphType&, const CTextureMorphEntry&);
