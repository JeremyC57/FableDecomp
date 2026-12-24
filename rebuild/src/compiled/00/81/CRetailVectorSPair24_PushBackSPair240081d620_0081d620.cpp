// std::vector<std::pair<EHeroMorphType, CTextureMorphEntry> >::push_back(const value_type& value) -- appends a 24-byte pair, growing the storage when it is full
// Leaf: ?push_back@?$vector@U?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@std@@V?$allocator@U?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@std@@@2@@std@@QAEXABU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0081D620, 86 bytes.
// Identity: its callee 0x0081C890 is _M_insert_overflow of the same vector.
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
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
typedef std::pair<EHeroMorphType, CTextureMorphEntry> TElem;
template void std::vector<TElem>::push_back(const TElem&);
