// void std::__make_heap<std::pair<EHeroMorphType, CParticleMorphs::CEntry> *, CKeyPairCompareLess<EHeroMorphType, CParticleMorphs::CEntry>, std::pair<EHeroMorphType, CParticleMorphs::CEntry>, int>(std::pair<EHeroMorphType, CParticleMorphs::CEntry> *, std::pair<EHeroMorphType, CParticleMorphs::CEntry> 
// Leaf: ??$__make_heap@PAU?$pair@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@std@@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@@U12@H@std@@YIXPAU?$pair@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@0@0V?$CKeyPairCompareLess@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@@0PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0081BB50, 119 bytes (+int3 pad), `ret 0Ch` (link-time __fastcall /Gr TU: first in
//   ecx, last in edx, then the empty comparator and the value-type / distance-type tag pointers on the stack).
// Callee: __adjust_heap(first, parent, len, T(*(first + parent)), comp) @ 0x0081AB40 (__fastcall, `ret 30h`; the manifest's
//   `_Adjust_heap<CDebugCone*,int,CDebugCone>` is propagated -- it sifts on the signed first dword).
// Caller: 0x0081D4E8, the __partial_sort of the same 40-byte pairs (0x0081D4D0).
// Label: the catalog's "std_make_heap_40ByteElement" is descriptive; the body is STLport `__make_heap`.
// Identity: the 0x66666667 / sar 4 divide is the 40-byte stride, the element the (long key, 36-byte payload) pair of the
//   landed _Sort_heap 0x0081C700 / sort 0x0081E090 family.
// Shape: the landed 0x00758C90 (44-byte) form with a 9-dword payload: `if (last - first < 2) return; len = last - first;
//   parent = (len - 2) / 2; for (;;) { __adjust_heap(first, parent, len, T(*(first + parent)), comp); if (parent == 0)
//   return; parent--; }` -- len and first homed in the 8-byte frame, the cursor first + parent strength-reduced into ebp,
//   the by-value pair built in the argument area by STLport pair's memberwise user copy constructor (key dword, then the
//   POD payload as `rep movsd` x9).
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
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
template void __fastcall std::__make_heap(std::pair<EHeroMorphType, CParticleMorphs::CEntry>*, std::pair<EHeroMorphType, CParticleMorphs::CEntry>*, CKeyPairCompareLess<EHeroMorphType, CParticleMorphs::CEntry>, std::pair<EHeroMorphType, CParticleMorphs::CEntry>*, int*);
