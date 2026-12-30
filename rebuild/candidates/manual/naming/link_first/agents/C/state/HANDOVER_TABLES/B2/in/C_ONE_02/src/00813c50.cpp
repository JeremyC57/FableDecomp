// CTCBoastingPodium::OnHeroBoast(long boast_id, CThingCreatureBase& hero) -- a live hero made a boast: pay its cost out of the hero's money, mark the boast as made and count one boasting position fewer
// Leaf: ?OnHeroBoast@CTCBoastingPodium@@QAEXJAAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00813C50, length 168 bytes (+ int3 padding), `ret 8`.
// Callees: CCharString(const char*, long) @ 0x0099EBF0 (the by-value "" script names), CQuestManager::GetBoast(long, CCharString) @ 0x004AF7A0 and
// CQuestManager::SetBoastAsMade(long, CCharString) @ 0x004B1A80 on CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass 0x013B89FC,
// CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020 (inside the expanded GetTC), CTCHeroStats::AddMoney(long, bool) @ 0x0057B327.
// Shape: the quest manager is read into a local before each call's arguments (inline helpers); each by-value CCharString is built straight in its argument slot
// (`push ecx ; mov ecx,esp`); the hero's address is tested although it is a reference.
#include "fable_compiler.h"
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBOASTINGPODIUM_ONHEROBOAST_ONE
#include "engine/CThingCreatureBase.h"
#include "engine/CVectorMap.h"
#include "engine/CCountedPointer.h"
#include "engine/CTCBoastingPodium.h"

template <class T> class CTBaseSingletonNoDefaultAlloc {              // the CRTP singleton base of CQuestManager
    static CCountedPointer<T> PClass;                                // 0x013B89FC ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@0V?$CCountedPointer@VCQuestManager@@@@A (private static)
public:
    static T& FABLE_FASTCALL Get() { return *PClass; }               // Ego_r / FableWin ?Get@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@SIAAVCQuestManager@@XZ (inline)
};

class CQuestManager { public:
    class CBoast { public:                      // Ego_r.pdb CQuestManager::CBoast
        long ID;                                // +0x00
        long Cost;                              // +0x04
        long Reward;                            // +0x08
    };
    CBoast* GetBoast(long id, CCharString scriptName);          // 0x004AF7A0
    void SetBoastAsMade(long id, CCharString scriptName);       // 0x004B1A80
};

FABLE_FORCEINLINE CQuestManager::CBoast* GetBoast(long id)
{
    CQuestManager* questManager = (&CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get());
    return questManager->GetBoast(id, "");
}

FABLE_FORCEINLINE void SetBoastAsMade(long id)
{
    CQuestManager* questManager = (&CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get());
    questManager->SetBoastAsMade(id, "");
}

class CTCHeroStats {
public:
    void AddMoney(long amount, bool showMessage);   // 0x0057B327
};

void CTCBoastingPodium::OnHeroBoast(long boast_id, CThingCreatureBase& hero)
{
    if (&hero && !hero.IsDead()) {
        CQuestManager::CBoast* boast = GetBoast(boast_id);
        if (boast && hero.HasTC(TCI_HERO_STATS))
            ((CTCHeroStats*)&hero.GetTC(TCI_HERO_STATS))->AddMoney(-boast->Cost, true);
    }
    SetBoastAsMade(boast_id);
    --LastPositionsWithBoastCount;
}
