// void std::__insertion_sort<std::pair<EHeroMorphType, CParticleMorphs::CEntry> *, CKeyPairCompareLess<EHeroMorphType, CParticleMorphs::CEntry>>(std::pair<EHeroMorphType, CParticleMorphs::CEntry> *, std::pair<EHeroMorphType, CParticleMorphs::CEntry> *, CKeyPairCompareLess<EHeroMorphType, CParticleMorp
// Leaf: ??$__insertion_sort@PAU?$pair@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@std@@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@@@std@@YIXPAU?$pair@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@0@0V?$CKeyPairCompareLess@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0081C4F0.
// Flags: /O2 /Oy /Gr
// Layout: retail stride 40; first dword key, remaining 9 dwords copied by rep movsd.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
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
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#define FABLE_RETAIL_STLP_SORT_COPY_BACKWARD_AUX_INLINE
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
typedef std::pair<EHeroMorphType, CParticleMorphs::CEntry> TMorphPair;
typedef CKeyPairCompareLess<EHeroMorphType, CParticleMorphs::CEntry> TMorphLess;
typedef CVectorMap<EHeroMorphType, CParticleMorphs::CEntry, TMorphLess> TMorphMap;

template void __fastcall std::__insertion_sort(TMorphPair*, TMorphPair*, TMorphLess);
