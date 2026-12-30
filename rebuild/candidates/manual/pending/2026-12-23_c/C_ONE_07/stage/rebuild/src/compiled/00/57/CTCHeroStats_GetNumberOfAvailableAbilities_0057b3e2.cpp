// CTCHeroStats::GetNumberOfAvailableAbilities() const -- how many of the abilities 1..19 the hero's abilities inventory has at some level
// Leaf: ?GetNumberOfAvailableAbilities@CTCHeroStats@@QBEJXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad_0x21[0x23] removed; map pointer made const (the row grades the const LowerBound).
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057B3E2, 93 bytes.
// Callees: std::bitset<>::test(size_t) @ 0x00410DE0 (the thing's component-presence bits),
//          CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound(const ETCInterfaceType&) @ 0x004365B0,
//          CTCInventoryAbilities::GetAbilityLevel(EHeroAbility) const @ 0x005EDE93 (-1 = not owned).
//
// Shape: a frame-pointer size TU (#pragma optimize("y", off) + optimize("s", on)). The parent thing's inline
// out-parameter GetInterface(&abilities, 0x6F) -- the landed 0x007BEA08/0x007BEA53 family body inlined: interface type
// held in edi (`push 6Fh ; pop edi`), presence test, the key stored in the `push ecx` frame word, the map advanced once
// (`add esi,44h`), end / larger key -> the end entry, the component into the out pointer (ebx) -- with the out
// pointer null-initialised (`xor ebx,ebx` before the test). Under the y-off/size pragma pair the template must be
// `__forceinline` (plain inline is emitted out of line and called). Then the counting loop `ability = 1 .. ability != 20`
// (`cmp esi,14h ; jne`) bumps the count for every level that is not -1.
// Layout: CTCBase::ParentThing +0x04; retail CThing: UsingComponents bitset +0x20, Components map {first, last} +0x44
// (PDB +0x48).
#include "engine/EHeroAbility.h"   // NF34: ?GetAbilityLevel@CTCInventoryAbilities@@QBEJW4EHeroAbility@@@Z (Ego_r + FableWin)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CTCHEROSTATS_PERSONALITY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

class CTCBase;

class CTCInventoryAbilities { public:
    long GetAbilityLevel(EHeroAbility ability) const;  // 0x005EDE93
};

#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#include "engine/CVectorMap.h"

#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

#include "engine/CTCHeroStats.h"
#ifdef _MSC_VER
#pragma optimize("y", off)
#pragma optimize("s", on)
#endif

long CTCHeroStats::GetNumberOfAvailableAbilities() const
{
    const CTCInventoryAbilities* abilities = 0;
    ParentThing->PeekTC(TCI_HERO_ABILITIES, &abilities);
    long available = 0;
    for (long ability = 1; ability != 20; ++ability) {
        if (abilities->GetAbilityLevel((EHeroAbility)ability) != -1)
            ++available;
    }
    return available;
}

#ifdef _MSC_VER
#pragma optimize("", on)   // mode at the end of the file = mode of the template copies: speed
#endif
