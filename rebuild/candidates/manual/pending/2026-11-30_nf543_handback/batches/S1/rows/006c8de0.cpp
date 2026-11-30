// CThingFilter_IsEligibleWitness::CThingFilter_IsEligibleWitness(COpinionDeed* deed, CThing* perpetrator, bool useHearing, CThingAICreature* notRecipient, CFaction* faction, bool reverseFactionSearch, bool unknownThreatSearch) -- build the witness filter chain for a deed; perceiving is skipped when the perpetrator's opinion source is always aware
// Leaf: ??0CThingFilter_IsEligibleWitness@@QAE@PBVCOpinionDeed@@AAVCThing@@_NPAVCThingAICreature@@PBVCFaction@@22@Z
// NF543 (2026-11-30; item 1, NF542 screen, NF533-1 header test): the self ??0CThingFilter_IsEligibleWitness@@QAE@PAVCOpinionDeed@@PAVCThing@@_NPAVCThingAICreature@@PAVCFaction@@22@Z respelled to the
//   Ego_r.pdb / FableWin.pdb spelling ??0CThingFilter_IsEligibleWitness@@QAE@PBVCOpinionDeed@@AAVCThing@@_NPAVCThingAICreature@@PBVCFaction@@22@Z (const COpinionDeed*, CThing& (R489-3: never
//   null-tested), const CFaction*; the row-local members and sub-filter ctors are unchanged: const_cast at the three initialisers); engine/CThingFilter_IsEligibleWitness.h declares it so. Old spelling bound by this row only (tracker rec).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006C8DE0, length 170 bytes, `ret 1Ch`, returns `this`.
// Callees: CInterfaceMap::LowerBound const @ 0x004365B0 (TC 0x50 = CTCOpinionSource).
// Identity: engine_api.tsv gives the seven-argument constructor (COpinionDeed*, CThing*, bool, CThingAICreature*,
//   CFaction*, bool, bool).
// Layout (Ego_r.pdb, 42 bytes, matches retail): Perpetrator +0, PDeed +4, HasOpinions (CThingFilter_HasTC, TC 0x4f) +8,
//   DeedTypeEnabled +0xc, IsPerceivingPerpetrator (thing, use-hearing flag) +0x10, IsNotRecipient +0x18, IsAllied +0x1c,
//   IsEnemy +0x20, UnknownThreatSearch +0x24, UseHearing +0x25, UsePerceiving +0x26, UseIsNot +0x27, UseFaction +0x28,
//   ReverseFactionSearch +0x29; retail CThing interface bitset +0x20 (TC 0x50 = word +0x28 bit 16), interface map
//   +0x44; CTCOpinionSource AlwaysAwareOf +0x75.
// Shape: every member in the initialiser list through the sub-filters' inline constructors (the deed type is the
//   null-safe `deed ? deed->Type : 0`); UsePerceiving is then narrowed in the body from the inline HasTC/GetTC lookup as
//   `UsePerceiving = UsePerceiving && !source->AlwaysAwareOf` -- the && over the known-true flag yields the full-register
//   0/1 (`xor eax,eax ; test dl,dl ; sete al`); a plain `= !x` (or == false, ternary, if/else, accessor) gives `sete dl`.
#include "fable_compiler.h"
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CTCOpinionSource { public:
    unsigned char _pad00[0x75];
    bool AlwaysAwareOf;                         // +0x75
};

class CThing {
public:
    unsigned char _pad00[0x20];
    unsigned long UsingComponents[9];           // +0x20 bitset<274>
    CInterfaceMap Components;                   // +0x44
    bool HasTC(long type) const
    {
        if (UsingComponents[type >> 5] & (1UL << (type & 31)))
            return true;
        return false;
    }
    template<class T> FABLE_FORCEINLINE T* GetTC(long interfaceType) const
    {
        ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
        const CInterfaceMap* map = &Components;
        const CInterfaceMap::value_type* it = map->LowerBound(type);
        if (it == map->end() || interfaceType < it->first)
            it = map->end();
        return (T*)it->second;
    }
};
class CThingAICreature;
class CFaction;
class COpinionDeed { public:
    long Type;                                  // +0x00 EOpinionDeedType
};

class CThingFilter_HasTC { public:
    long Type;
    CThingFilter_HasTC(long type) : Type(type) { }
};
struct CThingFilter_IsDeedTypeEnabled {
    long DeedType;
    CThingFilter_IsDeedTypeEnabled(long deedType) : DeedType(deedType) { }
};
struct CThingFilter_IsPerceivingThingAndIsThingPerceived {
    CThing* Thing;
    bool UseHearing;
    CThingFilter_IsPerceivingThingAndIsThingPerceived(CThing* thing, bool useHearing) : Thing(thing), UseHearing(useHearing) { }
};
class CThingFilter_IsNot { public:
    const void* Thing;
    CThingFilter_IsNot(const void* thing) : Thing(thing) { }
};
class CThingFilter_IsAlliedWithFaction { public:
    CFaction* Faction;
    CThingFilter_IsAlliedWithFaction(CFaction* faction) : Faction(faction) { }
};
struct CThingFilter_IsEnemyOfFaction {
    CFaction* Faction;
    CThingFilter_IsEnemyOfFaction(CFaction* faction) : Faction(faction) { }
};

class CThingFilter_IsEligibleWitness { public:
    CThing* Perpetrator;                                            // +0x00
    COpinionDeed* PDeed;                                            // +0x04
    CThingFilter_HasTC HasOpinions;                                 // +0x08
    CThingFilter_IsDeedTypeEnabled DeedTypeEnabled;                 // +0x0c
    CThingFilter_IsPerceivingThingAndIsThingPerceived IsPerceivingPerpetrator;   // +0x10
    CThingFilter_IsNot IsNotRecipient;                              // +0x18
    CThingFilter_IsAlliedWithFaction IsAllied;                      // +0x1c
    CThingFilter_IsEnemyOfFaction IsEnemy;                          // +0x20
    bool UnknownThreatSearch;                                       // +0x24
    bool UseHearing;                                                // +0x25
    bool UsePerceiving;                                             // +0x26
    bool UseIsNot;                                                  // +0x27
    bool UseFaction;                                                // +0x28
    bool ReverseFactionSearch;                                      // +0x29
    CThingFilter_IsEligibleWitness(const COpinionDeed* deed, CThing& perpetrator, bool useHearing, CThingAICreature* notRecipient,
        const CFaction* faction, bool reverseFactionSearch, bool unknownThreatSearch);
};

CThingFilter_IsEligibleWitness::CThingFilter_IsEligibleWitness(const COpinionDeed* deed, CThing& perpetrator, bool useHearing,
    CThingAICreature* notRecipient, const CFaction* faction, bool reverseFactionSearch, bool unknownThreatSearch)
    : Perpetrator(&perpetrator), PDeed(const_cast<COpinionDeed*>(deed)), HasOpinions(0x4f), DeedTypeEnabled(deed ? deed->Type : 0),
      IsPerceivingPerpetrator(&perpetrator, useHearing), IsNotRecipient(notRecipient), IsAllied(const_cast<CFaction*>(faction)), IsEnemy(const_cast<CFaction*>(faction)),
      UnknownThreatSearch(unknownThreatSearch), UseHearing(useHearing), UsePerceiving(true), UseIsNot(notRecipient != 0),
      UseFaction(faction != 0), ReverseFactionSearch(reverseFactionSearch)
{
    if (perpetrator.HasTC(0x50))
        UsePerceiving = UsePerceiving && !perpetrator.GetTC<CTCOpinionSource>(0x50)->AlwaysAwareOf;
}