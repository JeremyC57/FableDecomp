// Leaf: ?GetAllMorphsOfType@CParticleMorphs@@QBE_NW4EHeroMorphType@@AAV?$vector@VCEntry@CParticleMorphs@@V?$allocator@VCEntry@CParticleMorphs@@@std@@@std@@@Z
// CParticleMorphs::GetAllMorphsOfType(long, vector<CEntry>&) -- copy every particle-morph entry of the given hero morph type into the output vector; false when there is none
// Grade: RELOCATION_MATCH -- the blank CEntry is a value-initialised member (`CBlankEntry() : Entry() {}` wrapper temporary): VC7.1 zero-fills all nine dwords from one xor register and then runs the implicit ctor (CDefString -1) like retail; `CEntry()` / `= { 0 }` gave no or a scattered zero fill
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0081B160, length 192 bytes (`ret 8`; callers 0x0071C7FB / 0x0071CB28).
// Callees: the morph map's lower_bound @ 0x00819E60 and upper_bound @ 0x00819EC0 (landed as
//          CVectorMap_00819ec0::UpperBound_CVectorMap_00819ec0; both take the key by const reference),
//          vector<CParticleMorphs::CEntry>::resize(n, const T&) @ 0x0081DB00 (label propagated).
// Layout (PDB): CParticleMorphs is the CVectorMap<EHeroMorphType, CEntry> Morphs (a 12-byte retail vector of 40-byte
// pairs); CEntry (36 bytes): MorphType, Blending, Location, LocationName (CDefString, default -1), LocationIndex,
// ParticleIndex, SecondParticleIndex, StartAt/EndAtMorphStrength.
// Shape: the matching range is [lower_bound, upper_bound) (count = byte difference / 40); the output is resized
// with a value-initialised CEntry() temporary -- VC7.1 zero-fills all nine dwords and then runs the implicit
// constructor (the CDefString's -1) -- and each entry is copied as nine dwords (rep movsd).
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
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY   // 0x0081DB00
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"

struct CBlankEntry {
    CParticleMorphs::CEntry Entry;
    CBlankEntry() : Entry() { }
};

typedef std::pair<EHeroMorphType, CParticleMorphs::CEntry> SEntry;      // 40 bytes

bool CParticleMorphs::GetAllMorphsOfType(EHeroMorphType type, std::vector<CEntry>& out) const
{
    const SEntry* first = Morphs.LowerBound(type);
    const SEntry* last = Morphs.UpperBound(type);
    if (first != last) {
        long count = last - first;
        out.resize(count, CBlankEntry().Entry);
        for (long i = 0; i < count; ++i)
            out[i] = first[i].second;
        return true;
    }
    return false;
}
