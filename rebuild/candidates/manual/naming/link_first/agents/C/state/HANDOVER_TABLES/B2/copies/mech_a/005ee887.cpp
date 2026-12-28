// CTCInventoryAbilities::UpdateWillMorph() -- once initialised, sets the hero morph's will amount to the fraction of all potentially available ability levels (plus the will stat levels) the hero has reached
// Leaf: ?UpdateWillMorph@CTCInventoryAbilities@@QAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad_0x21[0x23] removed.
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Retail 0x005EE887, 278 bytes. Frame-pointer size TU: optimize("y", off) + ("s", on).
// Callees: std::bitset::test 0x00410DE0 + CVectorMap::LowerBound 0x0040F020 (two inline CThing::GetInterface lookups: the
// hero morph component 3 and the hero experience component 0x68), IsAbilityPotentiallyAvailable(EHeroAbility)
// 0x005EE02E, GetAbilityMaximumLevel(EHeroAbility) 0x005EDEA3 (landed), CTCHeroExperience::GetTrainableStatMaxLevel
// 0x006D6770 and the stat level getter 0x006D6520 (manifest "CTCInventoryAbilities::GetAbilityLevel" is propagated;
// called on the experience component with stat 9), the morph's will setter 0x0071BE80 (manifest "CTCHeroMorph::SetAge").
// Shape: both component pointers are out locals of the inline GetInterface, whose entry pick is ONE ternary (`(it == end ||
// wanted < it->type) ? end : it`; the if-form gives the second lookup a `jle ; mov eax,esi` select) -- the morph lookup returns early when absent;
// the two running sums are frame words (the reached-levels sum reuses the first lookup key's slot); `(float)reached /
// possible` is `fild ; fidiv`.
// Layout (retail; Ego_r.pdb names): Initialised +0x141 (PDB +0x159), Abilities vector<pair<long, CDefPointer>> +0x160.
#pragma optimize("s", on)

#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#include "engine/CVectorMap.h"
class CTCBase;
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CTCHeroMorph { public:                                // interface type 3
    void SetWill(float amount);                      // 0x0071BE80 ?SetWill@CTCHeroMorph@@QAEXM@Z (Ego_r / FableWin; donor UpdateWillMorph calls it)
};
#include "engine/EHeroTrainableStatType.h"
class CTCHeroExperience { public:                           // interface type 0x68
    long GetTrainableStatMaxLevel(EHeroTrainableStatType stat) const;   // 0x006D6770 (Ego_r.pdb / FableWin.pdb QBE)
    long GetTrainableStatLevel(EHeroTrainableStatType stat) const;      // 0x006D6520 (Ego_r.pdb / FableWin.pdb QBE)
};
struct SAbilityEntry {                               // pair<long, CDefPointer<const CHeroAbilityDef>>
    long Level;                                      // +0x00
    void* PDef;                                      // +0x04
};
struct CAbilityEntryVector {
    SAbilityEntry* first;
    SAbilityEntry* last;
    SAbilityEntry* end_of_storage;
    unsigned long size() const { return (unsigned long)(last - first); }
    SAbilityEntry& operator[](unsigned long n) { return *(first + n); }
};

enum EHeroAbility { };
class CTCInventoryAbilities { public:
    void* __vftable;
    CThing* ParentThing;                             // +0x04
    unsigned char _pad_0x008[0x141 - 0x008];
    bool Initialised;                                // +0x141
    unsigned char _pad_0x142[0x160 - 0x142];
    CAbilityEntryVector Abilities;                   // +0x160
    bool IsAbilityPotentiallyAvailable(EHeroAbility ability) const;   // 0x005EE02E
    long GetAbilityMaximumLevel(EHeroAbility ability) const;          // 0x005EDEA3
    void UpdateWillMorph();
};

void CTCInventoryAbilities::UpdateWillMorph()
{
    if (!Initialised)
        return;
    CTCHeroMorph* morph;
    if (!ParentThing->GetTC(TCI_APPEARANCE_MORPH, &morph))
        return;
    long possible = 0;
    long reached = 0;
    for (unsigned long i = 0; i < Abilities.size(); ++i) {
        if (IsAbilityPotentiallyAvailable((EHeroAbility)i)) {
            possible += GetAbilityMaximumLevel((EHeroAbility)i) + 1;
            reached += Abilities[i].Level + 1;
        }
    }
    CTCHeroExperience* experience;
    if (ParentThing->GetTC(TCI_HERO_EXPERIENCE, &experience)) {
        possible += experience->GetTrainableStatMaxLevel(HERO_STAT_WILL_MAGIC_POWER);
        reached += experience->GetTrainableStatLevel(HERO_STAT_WILL_MAGIC_POWER);
    }
    if (possible > 0)
        morph->SetWill((float)reached / possible);
}

#ifdef _MSC_VER
#pragma optimize("", on)   // mode at the end of the file = mode of the template copies: speed
#endif
