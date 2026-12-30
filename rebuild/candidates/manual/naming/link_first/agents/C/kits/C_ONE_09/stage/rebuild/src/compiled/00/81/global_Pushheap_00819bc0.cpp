// void std::__push_heap<std::pair<EHeroMorphType, CParticleMorphs::CEntry> *, int, std::pair<EHeroMorphType, CParticleMorphs::CEntry>, CKeyPairCompareLess<EHeroMorphType, CParticleMorphs::CEntry>>(std::pair<EHeroMorphType, CParticleMorphs::CEntry> *, int, int, std::pair<EHeroMorphType, CParticleMorphs
// Leaf: ??$__push_heap@PAU?$pair@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@std@@HU12@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@@@std@@YIXPAU?$pair@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@0@HHU10@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00819BC0, 95 bytes, `ret 0x30`.  No callees.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ASTAR_PUSHHEAP_PASS23
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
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
template void __fastcall std::__push_heap(std::pair<EHeroMorphType, CParticleMorphs::CEntry>*, int, int, std::pair<EHeroMorphType, CParticleMorphs::CEntry>, CKeyPairCompareLess<EHeroMorphType, CParticleMorphs::CEntry>);
