// std::vector<std::pair<EHeroMorphType, CParticleMorphs::CEntry> >::_M_fill_insert(position, n, x) -- STLport 4.6: n copies in place, or by _M_insert_overflow when the capacity is too small
// Leaf: ?_M_fill_insert@?$vector@U?$pair@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@std@@V?$allocator@U?$pair@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@std@@@2@@std@@QAEXPAU?$pair@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@2@IABU32@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0081CD00, 647 bytes.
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
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_DECL_ONLY
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CRGBCOLOUR_CURSOR_COPY_INLINE_PASS22
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_THEME_FILL_HELPERS_PASS30
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
typedef std::pair<EHeroMorphType, CParticleMorphs::CEntry> TEntry;
extern template TEntry* __fastcall std::__copy_backward_ptrs<TEntry*, TEntry*>(TEntry*, TEntry*, TEntry*, const std::__false_type&);   // 0x0081A4F0, called
template void std::vector<TEntry>::_M_fill_insert(TEntry*, size_t, const TEntry&);
