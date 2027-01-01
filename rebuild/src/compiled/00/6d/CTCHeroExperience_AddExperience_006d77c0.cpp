// CTCHeroExperience::AddExperience(long) -- scales the amount by the pickup multiplier, books it, clamps the spendable pool, may give the experience tutorial, queues a pickup display entry and reports the stat and scoreboard
// Leaf: ?AddExperience@CTCHeroExperience@@QAEXJ@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 4 (2026-11-05), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Naming wave 18: the global stand-in g_FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Naming wave 18: the global stand-in g_pQuestManager (0x013B89FC) is the private static CCountedPointer<CQuestManager>
//   CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006D77C0, 407 bytes (+ int3 padding), `ret 4`.
// Callees: __ftol2 0x00BFEA70, CTCBase::GetDefinitionManager 0x006869D0 (twice: +0xDC hero-stats def, MaximumExpToSpend +0x60,
// ExpToSpendAtWhichToDisplayTutorial +0x64 = PDB - 4), CQuestManager::IsBetweenQuestStartAndFinishScreens 0x004AF290 on the
// singleton 0x013B89FC, CThingCreatureBase::IsInMelee 0x00661E80 (Ego_r.pdb), CVectorMap::LowerBound 0x0040F020 (three inline
// interface lookups: CTCHero 0x29, CTCHeroStats 4, CTCHeroOnlineScoreboard 0x10D), CTCHero::GiveTutorialForCategory
// 0x006C9FA0, malloc 0x00BFEA0E (STLport list node), CTCHeroStats::AddHeroStatExperience 0x0057A8DA,
// CTCHeroOnlineScoreboard::UpdateScoreForActivity 0x0055F3B0.
// Shape: the pickup multiplier is the landed inline GetExperiencePickUpMultiplier (`+ 1.0` then ftol, clamped to >= 1);
// the spendable clamp is an upper-only GFLimit taking the def maximum by reference (`add eax,60h ; mov eax,[eax]`); the
// tutorial lookup is the checked out-parameter GetInterface, the stats and scoreboard lookups the unchecked one (the absent
// arm reads the never-written out pointer from the dead `amount` slot the key was homed in); the entry pick is one ternary
// so the component lands straight in ecx. Pickups.push_back(pair(2 s of frames, added)) is STLport's insert(end(), x)
// with the old tail read once into a local before linking.
// Model: CTCHeroExperience in its retail layout (12-byte STLport vectors, 4-byte lists): engine/CTCHeroExperience.h carries
// the Ego_r.pdb debug-STL offsets (TrainableStatLevels +0x28, PDef +0x70), so the class is modelled locally as the landed
// 0x006D64B0 / 0x006D7170 do; only the members this body touches are typed.
#include "fable_compiler.h"
#include <stddef.h>

extern "C" void* __cdecl malloc(size_t size);       // 0x00BFEA0E
class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};

template <class T> FABLE_FORCEINLINE void GFLimitHigh(T& value, const T& hi)
{
    if (value > hi)
        value = hi;
}

struct CTCBaseComponent;

class CTCBase;
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThingCreatureBase : public CThing { public:
    bool IsInMelee() const;                     // 0x00661E80
};

#include "engine/CCountedPointer.h"
template <class T> class CTBaseSingletonNoDefaultAlloc {              // the CRTP singleton base of CQuestManager
    static CCountedPointer<T> PClass;                                // 0x013B89FC ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@0V?$CCountedPointer@VCQuestManager@@@@A (private static)
public:
    static T& __fastcall Get() { return *PClass; }                   // Ego_r / FableWin ?Get@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@SIAAVCQuestManager@@XZ (inline)
};
class CQuestManager { public: bool IsBetweenQuestStartAndFinishScreens() const; };   // 0x004AF290

#define FABLE_RETAIL_TUTORIAL_CATEGORIES_PASS26   // NF315: the shared ETutorialCategory enum (Ego_d TPI 0xCE58) for the PDB parameter type
#include "engine/ETutorialCategory.h"
class CTCHero { public: bool GiveTutorialForCategory(ETutorialCategory category, bool force); };   // 0x006C9FA0 (NF315: ?GiveTutorialForCategory@CTCHero@@QAE_NW4ETutorialCategory@@_N@Z, Ego_r + FableWin)
#include "engine/EHeroExperienceStatCategory.h"
// NF113 (PRIORITY q4948): the row-local CTCHeroStats declaration respelled in place to the Ego_r.pdb + FableWin.pdb member
//   ?AddHeroStatExperience@CTCHeroStats@@QAEXW4EHeroExperienceStatCategory@@J@Z (was QAEXJJ); the call passes category value 3 as before.
class CTCHeroStats { public: void AddHeroStatExperience(EHeroExperienceStatCategory category, long amount); };   // 0x0057A8DA
class CTCHeroOnlineScoreboard { public: enum EOnlineScoreboardActivity { };   /* NF35: nested enum, Ego_r + FableWin ?UpdateScoreForActivity@CTCHeroOnlineScoreboard@@QAEXW4EOnlineScoreboardActivity@1@M_N@Z */
    void UpdateScoreForActivity(EOnlineScoreboardActivity activity, float score, bool onlyIfBetter); };   // 0x0055F3B0

class CHeroStatsDef { public:
    unsigned char _pad00[0x60];
    long MaximumExpToSpend;                     // +0x60
    long ExpToSpendAtWhichToDisplayTutorial;    // +0x64
};

class CGameDefinitionManager { public:
    unsigned char  _pad00[0xdc];
    CHeroStatsDef* PHeroStatsDef;               // +0xdc
};

class CHeroExperienceDef { public:
    unsigned char _base[0x64];
    float ExperienceMultiplierParamPerUnitComboMultiplier;  // +0x64
};

struct CListNodeBase {
    CListNodeBase* _M_next;
    CListNodeBase* _M_prev;
};
template <class T> struct CListNode : CListNodeBase { T _M_data; };

template <class T> struct CRetailList {         // STLport list<T>: the header-node pointer only (4 bytes)
    CListNode<T>* _M_node;
    struct iterator {
        CListNodeBase* _M_node;
        iterator(CListNodeBase* n) : _M_node(n) { }
        iterator(const iterator& o) : _M_node(o._M_node) { }
    };
    iterator end() { return iterator(_M_node); }
    CListNode<T>* _M_create_node(const T& x)
    {
        CListNode<T>* p = (CListNode<T>*)malloc(sizeof(CListNode<T>));
        new (&p->_M_data) T(x);
        return p;
    }
    iterator insert(iterator position, const T& x)
    {
        CListNodeBase* tmp = _M_create_node(x);
        CListNodeBase* prev = position._M_node->_M_prev;
        tmp->_M_next = position._M_node;
        tmp->_M_prev = prev;
        prev->_M_next = tmp;
        position._M_node->_M_prev = tmp;
        return tmp;
    }
    void push_back(const T& x) { insert(end(), x); }
};

struct SPickup {                                // pair<long,long>
    long first;
    long second;
    SPickup(long a, long b) : first(a), second(b) { }
    SPickup(const SPickup& o) : first(o.first), second(o.second) { }
};

class CTCBase
{
public:
    virtual void v00();
protected:
    const CGameDefinitionManager& GetDefinitionManager() const;   // 0x006869D0
};

class CTCHeroExperience : public CTCBase {
public:
    CThing* ParentThing;                                    // +0x04
    bool ToBeRemoved;                                       // +0x08
    bool IsInGlobalUpdateTCs;                               // +0x09
    long FishingLevel;                                      // +0x0c
    long TotalExperiencePoints;                             // +0x10
    long ExperiencePointsAvailableToSpend;                  // +0x14
    long* StatExperiencePoints[3];                          // +0x18
    long* TrainableStatLevels[3];                           // +0x24
    float ExperienceMultiplierParam;                        // +0x30
    float LastExperienceMultiplierParam;                    // +0x34
    long ExperienceAttenuationTimer;                        // +0x38
    bool AbleToGainExperience;                              // +0x3c
    CRetailList<SPickup> Pickups;                           // +0x40
    long* ExperienceSpentOnStats[3];                        // +0x44
    void* AttackHistory;                                    // +0x50
    CHeroExperienceDef* PDef;                               // +0x54

private:
    long GetExperiencePickupMultiplierForParam(float param) const   // ?GetExperiencePickupMultiplierForParam@CTCHeroExperience@@ABEJM@Z
    {
        long multiplier = (long)(param / PDef->ExperienceMultiplierParamPerUnitComboMultiplier + 1.0);
        if (multiplier < 1)
            multiplier = 1;
        return multiplier;
    }
public:
    long GetExperiencePickUpMultiplier() const { return GetExperiencePickupMultiplierForParam(ExperienceMultiplierParam); }
    void AddExperience(long amount);
};

void CTCHeroExperience::AddExperience(long amount)
{
    if (!AbleToGainExperience)
        return;
    long added = GetExperiencePickUpMultiplier() * amount;
    TotalExperiencePoints += added;
    ExperiencePointsAvailableToSpend += added;
    GFLimitHigh(ExperiencePointsAvailableToSpend, GetDefinitionManager().PHeroStatsDef->MaximumExpToSpend);
    if (ExperiencePointsAvailableToSpend > GetDefinitionManager().PHeroStatsDef->ExpToSpendAtWhichToDisplayTutorial
        && !CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get().IsBetweenQuestStartAndFinishScreens()
        && !((CThingCreatureBase*)ParentThing)->IsInMelee()) {
        CTCHero* hero;
        if (ParentThing->GetTC(TCI_HERO, &hero))
            hero->GiveTutorialForCategory(TUTORIAL_CATEGORY_LEVELLING_UP, false);
    }
    Pickups.push_back(SPickup((long)(CMainGameComponent::GetConstantFPS() * 2.0f), added));
    CTCHeroStats* stats;
    ParentThing->GetTC(TCI_HERO_STATS, &stats);
    stats->AddHeroStatExperience((EHeroExperienceStatCategory)3, added);
    CTCHeroOnlineScoreboard* scoreboard;
    ParentThing->GetTC(TCI_HERO_ONLINE_SCOREBOARD, &scoreboard);
    scoreboard->UpdateScoreForActivity((CTCHeroOnlineScoreboard::EOnlineScoreboardActivity)3, (float)TotalExperiencePoints, false);
}