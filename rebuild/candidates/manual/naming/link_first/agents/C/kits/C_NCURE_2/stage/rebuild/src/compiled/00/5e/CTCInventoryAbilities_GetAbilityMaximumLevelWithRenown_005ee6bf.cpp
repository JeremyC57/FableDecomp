// CTCInventoryAbilities::GetAbilityMaximumLevelWithRenown(EHeroAbility) -- the ability's maximum level, one lower when the hero's morality is on the wrong side for the ability's morality cost
// Leaf: ?GetAbilityMaximumLevelWithRenown@CTCInventoryAbilities@@QAEJW4EHeroAbility@@@Z
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() called (0x00410DE0); bitset pad _pad_0x21[0x23] removed.
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005EE6BF, 189 bytes; frame-pointer size TU
// (`#pragma optimize("s", on)`), `ret 4`.
// Callees: CTCInventoryAbilities::GetAbilityMaximumLevel(EHeroAbility) @ 0x005EDEA3 (landed), std::bitset::test
//          @ 0x00410DE0, CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound @ 0x0040F020, CTCHeroStats::
//          GetMoralityPercentage() const @ 0x0057A690 (landed), CTCInventoryAbilities::GetAbilityMoralityCostFactor
//          (EHeroAbility) @ 0x005EDFF7 (landed); globals 1e-4f @ 0x0129BA3C, the double literals 0.33 / 0.66.
// Shape: the maximum and the morality are named locals spilled to the frame -- the morality declared first so it
// takes [ebp-8], the word the zeroed hero-stats out pointer (interface 4, CThing::GetTC) and its
// key also use; the cost factor stays on the FPU. Two separate `if (...) return max - 1;` tests
// (`morality > 0.33 && cost < -eps`, `morality < 0.66 && cost > eps`; `-eps` is `fld ; fchs` of the extern
// epsilon) give retail's block order and the merged `max - 1` tail (one `||` condition inverts the first block).
// Layout: CTCBase ParentThing +0x04; the thing's interface bitset +0x20, map +0x44.
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_LEVELUP
#define FABLE_RETAIL_CTCHEROSTATS
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#pragma optimize("s", on)
#include "engine/CTCHeroStats.h"
#include "engine/EHeroExperienceStatCategory.h"
#include "engine/CTCInventoryAbilities.h"

extern const float DELTA_NOTIONAL_ZERO;           // 0x0129BA3C (1e-4f)

long CTCInventoryAbilities::GetAbilityMaximumLevelWithRenown(EHeroAbility ability)
{
    float morality;
    long maxLevel = GetAbilityMaximumLevel(ability);
    CTCHeroStats* stats = 0;
    ParentThing->GetTC(TCI_HERO_STATS, &stats);
    morality = stats->GetMoralityPercentage();
    float costFactor = GetAbilityMoralityCostFactor(ability);
    if (morality > 0.33 && costFactor < -DELTA_NOTIONAL_ZERO)
        return maxLevel - 1;
    if (morality < 0.66 && costFactor > DELTA_NOTIONAL_ZERO)
        return maxLevel - 1;
    return maxLevel;
}
// Template instances are compiled with the optimize mode at the end of the source. Their homes in Fable.exe (0x0040F020) are /O2 /Oy bodies,
// so the command-line mode is restored here.
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
