// CParticleMorphs::Add(const CParticleMorphs::CEntry& entry) -- append (entry.MorphType, entry) to the particle-morph map's vector, then re-sort the map by morph type
// Leaf: ?Add@CParticleMorphs@@QAEXABVCEntry@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0081B490, 122 bytes (+int3 pad), `ret 4`. Ego_r.pdb `?Add@CParticleMorphs@@QAEXABVCEntry@1@@Z`.
//   No direct caller or reference (an out-of-line copy; the def loader inlines it).
// Callees: vector<pair<EHeroMorphType, CEntry> >::_M_insert_overflow(pos, const T&, const __false_type&, size_type, bool)
//   @ 0x0081C990 (`ret 14h`), sort<pair<EHeroMorphType, CEntry>*, CKeyPairCompareLess> @ 0x0081E090 (landed, __fastcall
//   first/last in ecx/edx, the 1-byte comparator by value).
// Label: the catalog's "_Pop_heap_0<CDebugSphere*,CDebugSphere>" is propagated; the PDB names CParticleMorphs::Add(const
//   CEntry&) and the body is the CWoundMorphs::Add 0x007577F0 shape over the 40-byte particle-morph pairs (Ego_r.pdb
//   CParticleMorphs::Morphs = CVectorMap<EHeroMorphType, CEntry>; retail STLport vector 12 bytes, Compare +0xC, Dirty +0xD).
// Shape: the pair temporary is built FIRST in the frame (key = entry.MorphType, then the whole 36-byte entry as
//   `rep movsd` x9), STLport `push_back` is inline (placement copy with its null test, `add [ebx+4],28h`; else
//   _M_insert_overflow with the empty __false_type homed in the dead `entry` slot), then `Dirty = true` and the map's inline
//   Sort -- `if (Dirty) { sort(begin, end, Compare); Dirty = false; }`, the test folded -- which passes the 1-byte comparator
//   by value (`xor edx,edx ; mov dl,[ebx+0Ch] ; push edx`).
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
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CPARTICLEMORPHS_ADD
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"

void CParticleMorphs::Add(const CParticleMorphs::CEntry& entry)
{
    Morphs.Insert(EHeroMorphType(entry.MorphType), entry);
    Morphs.Sort();
}
