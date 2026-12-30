// public: void __thiscall CVectorMap<EHeroMorphType, CParticleMorphs::CEntry, CKeyPairCompareLess<EHeroMorphType, CParticleMorphs::CEntry>>::Insert(EHeroMorphType const &, CParticleMorphs::CEntry const &)
// Leaf: ?Insert@?$CVectorMap@W4EHeroMorphType@@VCEntry@CParticleMorphs@@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@@@@QAEXABW4EHeroMorphType@@ABVCEntry@CParticleMorphs@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0081D820, 122 bytes (+int3 pad), `ret 8`. No direct caller or reference (an
//   unreferenced out-of-line copy of the inline CVectorMap::Add; the morph loaders inline it).
// Callee: vector<pair<EHeroMorphType, CParticleMorphs::CEntry> >::_M_insert_overflow(pos, x, tag, 1, true) @ 0x0081C990
//   (`ret 14h`; also called from 0x0081B4E4 / 0x0081CE36 / 0x0081D6BF).
// Label: the catalog's "_Pop_heap_0<CDebugSphere*,CDebugSphere>" is propagated (byte-identical skeleton family).
// Identity: the 40-byte stride with a signed first-dword key is the CParticleMorphs map (Ego_r.pdb CParticleMorphs::Morphs
//   = CVectorMap<EHeroMorphType, CEntry>, CEntry 36 bytes -- the landed GetAllMorphsOfType 0x0081B160 walks the same
//   vector); the retail STLport vector is 12 bytes, so Compare is the byte at +0xC and Dirty the byte at +0xD.
// Shape: the landed CVectorMap::Add 0x00759570 with a 36-byte value: the pair temporary is built FIRST in the frame (key
//   dword, then the entry as `rep movsd` x9), then STLport `push_back(const T&)` inline: the placement `_Construct` with its
//   null test (pair's memberwise user copy ctor), `++_M_finish` re-read from the member, else _M_insert_overflow with the
//   empty __false_type homed in the dead `key` argument slot; `Dirty = true` duplicated into both exits.
// Name: the CVectorMap / CParticleMorphs member of FableWin.pdb and Ego_r.pdb; it reaches the sort of the particle morphs
//   (0x0081E090).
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
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#define FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_OUTOFLINE
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"

template void CVectorMap<EHeroMorphType, CParticleMorphs::CEntry, CKeyPairCompareLess<EHeroMorphType, CParticleMorphs::CEntry> >::Insert(const EHeroMorphType&, const CParticleMorphs::CEntry&);
