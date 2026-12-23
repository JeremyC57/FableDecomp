// std::vector<std::pair<EHeroMorphType, CTextureMorphEntry> >::operator=(const vector&) -- STLport 4.6 _vector.c: reallocate when the source outgrows the capacity, else copy over the live elements and construct the tail; returns *this
// Leaf: ??4?$vector@U?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@std@@V?$allocator@U?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@std@@@2@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E6F74, 331 bytes, thiscall, `ret 4`; size TU
// Identity: CHeroMorphDef::operator= 0x004E6F0B calls it at +0x28, TextureMorphs (Ego_r.pdb), whose element of 24 bytes is copied as a word and five words.
// Callees: _M_allocate_and_copy 0x004E70CF and _M_clear 0x004E70C1, both out of line.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type; it was the operator= of a made-up class.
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
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_COPY_SIZE_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
#pragma optimize("s", on)
template std::vector<std::pair<EHeroMorphType, CTextureMorphEntry> >& std::vector<std::pair<EHeroMorphType, CTextureMorphEntry> >::operator=(const std::vector<std::pair<EHeroMorphType, CTextureMorphEntry> >&);
