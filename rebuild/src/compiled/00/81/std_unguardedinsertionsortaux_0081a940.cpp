// void std::__unguarded_insertion_sort_aux<std::pair<EHeroMorphType, CParticleMorphs::CEntry> *, std::pair<EHeroMorphType, CParticleMorphs::CEntry>, CKeyPairCompareLess<EHeroMorphType, CParticleMorphs::CEntry>>(std::pair<EHeroMorphType, CParticleMorphs::CEntry> *, std::pair<EHeroMorphType, CParticleMo
// Leaf: ??$__unguarded_insertion_sort_aux@PAU?$pair@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@std@@U12@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@@@std@@YIXPAU?$pair@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@0@00V?$CKeyPairCompareLess@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@@@Z
// Retail: Fable.exe @ 0x0081A940, 98 bytes, `ret 8`: __fastcall (the algorithm TUs are /Gr), first in ecx, last in edx;
// the value-type tag pointer and the empty 4-byte predicate on the stack.
// Callers: 0x0081B877 and 0x0081D3D6 (the __final_insertion_sort front ends of this element).
// Label: catalogued `_Fill<CHeroMarriageInfo*,CHeroMarriageInfo>`, a propagated name (CHeroMarriageInfo is 24 bytes in
// Ego_r.pdb; this stride is 0x28). The element is the (long key, 36-byte POD) pair of the landed sort_heap 0x0081C700
// and __adjust_heap 0x0081AB40 (this chunk), signed key compare; its real types are not recoverable from these bytes.
// Shape: STLport `__unguarded_insertion_sort_aux` with `__unguarded_linear_insert(i, Tp(*i), comp)` inlined: the
// value is rebuilt in the frame by the pair's user copy constructor (key, then `rep movsd` x9), the shifts and the
// final drop are the trivial 10-dword `rep movsd` assignment.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_UNGUARDED_INSERTION_SORT_AUX_BODY
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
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
template void __fastcall std::__unguarded_insertion_sort_aux(std::pair<EHeroMorphType, CParticleMorphs::CEntry>*, std::pair<EHeroMorphType, CParticleMorphs::CEntry>*, std::pair<EHeroMorphType, CParticleMorphs::CEntry>*, CKeyPairCompareLess<EHeroMorphType, CParticleMorphs::CEntry>);
