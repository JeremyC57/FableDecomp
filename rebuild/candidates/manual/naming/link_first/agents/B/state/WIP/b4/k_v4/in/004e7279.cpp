// std::vector<std::pair<EHeroMorphType, CParticleMorphs::CEntry> >::_M_allocate_and_copy(size_type n, const std::pair<EHeroMorphType, CParticleMorphs::CEntry>* first, const std::pair<EHeroMorphType, CParticleMorphs::CEntry>* last) -- STLport 4.6 _vector.h: allocate n elements (none for zero) and copy-construct [first, last) into them; returns the block
// Leaf: ??$_M_allocate_and_copy@PBU?$pair@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@std@@@?$vector@U?$pair@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@std@@V?$allocator@U?$pair@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@std@@@2@@std@@IAEPAU?$pair@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@1@IPBU21@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E7279, 79 bytes, `ret 0Ch` (size-optimised TU: unaligned entry,
//   `pop ecx` after malloc, `push 9 ; pop ecx`). `this` (the vector) is never read: the allocator is empty.
// Identity (proven): its one caller is the operator= of the same vector, 0x004E711E, which binds this name.
// Callees: malloc 0x00BFEA0E (not called for n == 0).
// Form: explicit instantiation of the protected member template of stlport/fable_containers.h on the element of engine/CTCHeroMorph.h; it had a vector of its own.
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
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
#pragma optimize("s", on)
template std::pair<EHeroMorphType, CParticleMorphs::CEntry>* std::vector<std::pair<EHeroMorphType, CParticleMorphs::CEntry> >::_M_allocate_and_copy<const std::pair<EHeroMorphType, CParticleMorphs::CEntry>*>(unsigned int, const std::pair<EHeroMorphType, CParticleMorphs::CEntry>*, const std::pair<EHeroMorphType, CParticleMorphs::CEntry>*);
