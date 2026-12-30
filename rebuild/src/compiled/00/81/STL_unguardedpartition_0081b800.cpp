// std::pair<EHeroMorphType, CParticleMorphs::CEntry> * std::__unguarded_partition<std::pair<EHeroMorphType, CParticleMorphs::CEntry> *, std::pair<EHeroMorphType, CParticleMorphs::CEntry>, CKeyPairCompareLess<EHeroMorphType, CParticleMorphs::CEntry>>(std::pair<EHeroMorphType, CParticleMorphs::CEntry> *
// Leaf: ??$__unguarded_partition@PAU?$pair@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@std@@U12@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@@@std@@YIPAU?$pair@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@0@PAU10@0U10@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0081B800, 109 bytes, `ret 2Ch` (link-time __fastcall /Gr TU: first in ecx, last in
//   edx, the 0x28-byte pivot and the empty comparator on the stack: 0x28 + 4 = 0x2C). No callees.
// Label: the catalog's "std_partition_10ElementSwap" is descriptive; the body is STLport `__unguarded_partition`, the
//   40-byte instance of the landed 0x00758B70 (44-byte wound-morph pairs) -- the element is the (long, 36-byte POD) pair
//   of the landed _Sort_heap 0x0081C700 / sort 0x0081E090 family (signed key compare, `jge`/`jl`).
// Shape: STLport `for (;;) { while (comp(*first, pivot)) ++first; --last; while (comp(pivot, *last)) --last; if (!(first
//   < last)) return first; iter_swap(first, last); ++first; }` with the pivot key held in ebx; the inlined `__iter_swap`
//   temporary (pair copy ctor: key dword, then `rep movsd` x9) is homed in the dead pivot argument slot, the two
//   assignments are the implicit `rep movsd` x10.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_SORT_INTERNALS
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
template std::pair<EHeroMorphType, CParticleMorphs::CEntry>* __fastcall std::__unguarded_partition(std::pair<EHeroMorphType, CParticleMorphs::CEntry>*, std::pair<EHeroMorphType, CParticleMorphs::CEntry>*, std::pair<EHeroMorphType, CParticleMorphs::CEntry>, CKeyPairCompareLess<EHeroMorphType, CParticleMorphs::CEntry>);
