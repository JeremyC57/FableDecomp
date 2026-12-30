// void std::__adjust_heap<std::pair<EHeroMorphType, CParticleMorphs::CEntry> *, int, std::pair<EHeroMorphType, CParticleMorphs::CEntry>, CKeyPairCompareLess<EHeroMorphType, CParticleMorphs::CEntry>>(std::pair<EHeroMorphType, CParticleMorphs::CEntry> *, int, int, std::pair<EHeroMorphType, CParticleMorp
// Leaf: ??$__adjust_heap@PAU?$pair@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@std@@HU12@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@@@std@@YIXPAU?$pair@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@0@HHU10@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@@@Z
// Retail: Fable.exe @ 0x0081AB40, 154 bytes, `ret 30h`: __fastcall (the algorithm TUs are /Gr), first in ecx -> ebx,
// holeIndex in edx; len, the 40-byte value and the empty 4-byte predicate on the stack (4 + 40 + 4 = 0x30).
// Callers: the landed sort_heap 0x0081C700 (and its pop_heap/make_heap relatives over the same 40-byte element).
// Callee: __push_heap 0x00819BC0 (landed as _Push_heap over the same 40-byte record).
// Label: catalogued `_Adjust_heap<CDebugCone*,int,CDebugCone>`, a propagated name: Ego_r.pdb CDebugCone is 40 bytes but
// starts with a float vector and sorts by a float at +36, while this row compares the first dword SIGNED
// (`cmp esi,edi ; jge`). The element is a pair of a long key and a 36-byte POD payload (the landed sort_heap
// 0x0081C700 models it the same way, SKeyedBlock40); its real type is not recoverable from these bytes.
// Shape: the 0x008175D0 STLport `__adjust_heap`; the element moves are the trivial 10-dword `rep movsd`
// assignment, the value is copied into __push_heap's argument area by the pair's user copy constructor
// (`mov [eax],ecx ; lea edi,[eax+4] ; rep movsd` x9: key, then the payload block).
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ADJUST_HEAP_BODY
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
template void __fastcall std::__adjust_heap(std::pair<EHeroMorphType, CParticleMorphs::CEntry>*, int, int, std::pair<EHeroMorphType, CParticleMorphs::CEntry>, CKeyPairCompareLess<EHeroMorphType, CParticleMorphs::CEntry>);
