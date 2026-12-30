// void std::__partial_sort<std::pair<EHeroMorphType, CParticleMorphs::CEntry> *, std::pair<EHeroMorphType, CParticleMorphs::CEntry>, CKeyPairCompareLess<EHeroMorphType, CParticleMorphs::CEntry>>(std::pair<EHeroMorphType, CParticleMorphs::CEntry> *, std::pair<EHeroMorphType, CParticleMorphs::CEntry> *,
// Leaf: ??$__partial_sort@PAU?$pair@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@std@@U12@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@@@std@@YIXPAU?$pair@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@0@000V?$CKeyPairCompareLess@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0081D4D0, 175 bytes (+int3 pad), `ret 0Ch` (link-time __fastcall /Gr TU: first in ecx,
//   middle in edx, then last, the value-type tag pointer and the empty comparator on the stack).
// Callees: __make_heap @ 0x0081BB50 (first, middle, comp, 0, 0), __adjust_heap @ 0x0081AB40 (the inlined __pop_heap),
//   sort_heap @ 0x0081C700 (landed as `_Sort_heap`, `ret 4`).
// Label: the catalog's "swap<CDebugSphere>" is propagated; the body is STLport `__partial_sort`, the 40-byte instance of
//   the landed 0x00759420 (the particle-morph pairs of the landed _Sort_heap 0x0081C700 / sort 0x0081E090 family).
// Shape: STLport `make_heap(first, middle, comp); for (i = middle; i < last; ++i) if (comp(*i, *first)) __pop_heap(first,
//   middle, i, T(*i), comp, DISTANCE_TYPE(first)); sort_heap(first, middle, comp);` with make_heap and __pop_heap inline:
//   T(*i) is a frame temporary (pair copy ctor: key dword, then `rep movsd` x9), `*i = *first` the implicit `rep movsd`
//   x10, the __adjust_heap value argument copied memberwise into the argument area; middle is homed in the frame and
//   reloaded after each pop.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_PARTIAL_SORT_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_INLINE_MAKE_HEAP
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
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
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CRGBCOLOUR_CURSOR_COPY_INLINE_PASS22
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_OWNER_PASS26
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#define FABLE_RETAIL_CTEXTUREMORPHS_ADD
#define FABLE_RETAIL_CPARTICLEMORPHS_ADD
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
typedef std::pair<EHeroMorphType, CParticleMorphs::CEntry> TMorphPair;
typedef CKeyPairCompareLess<EHeroMorphType, CParticleMorphs::CEntry> TMorphLess;
typedef CVectorMap<EHeroMorphType, CParticleMorphs::CEntry, TMorphLess> TMorphMap;
template void __fastcall std::__partial_sort(std::pair<EHeroMorphType, CParticleMorphs::CEntry>*, std::pair<EHeroMorphType, CParticleMorphs::CEntry>*, std::pair<EHeroMorphType, CParticleMorphs::CEntry>*, std::pair<EHeroMorphType, CParticleMorphs::CEntry>*, CKeyPairCompareLess<EHeroMorphType, CParticleMorphs::CEntry>);
