// CTCInventoryAbilities::InitialiseAbilities() -- binds every HERO_ABILITY def to its ability slot and clears the experience spent on it, then sizes the received-ability order list from the UI misc-things def
// Leaf: ?InitialiseAbilities@CTCInventoryAbilities@@QAEXXZ
// Retail 0x005EEDE2, 260 bytes. Frame-pointer size TU (optimize("s", on)).
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, CTCBase::GetDefinitionManager 0x006869D0
// const, CDefinitionManager::GetNoInstantiatedDefsOfType(const CCharString&) const 0x009AD3B0, GetDef<CHeroAbilityDef>(const
// CCharString&, long, CDefPointer<const CHeroAbilityDef>*) const 0x005F89F2, CTCInventoryAbilities::GetMiscThingsDef() const
// 0x005EE3B3 (const CDefPointer<const NUISystem::CUIMiscThingsDef> by value),
// vector<EHeroAbility>::resize(n, const EHeroAbility&) 0x005F9DF8 (manifest "CArray<pair<long,long>>::push_back"),
// the defs' slot 1 on release.
// Shape: both type names convert implicitly (built first, re-addressed with `lea`); the count lives in a block that
// closes before the misc-things def, so its frame word is reused by the resize value temporary, and the type-name
// temporary's word is reused by the loop index. Each loop pass binds a fresh def pointer (inline zeroing ctor) into
// Abilities[def->Ability] through the inline operator= (old def released and zeroed, the new one add-ref'd), and the
// def pointers release without a null test. The palette count is read into a local before the resize call so the misc load precedes the
// value temporary's zero store.
// The whole row is on the shared headers; GetMiscThingsDef has the body of its home 0x005EE3B3, so that this object's copies are equal to their homes.
// Layout: the shared engine/CTCInventoryAbilities.h, CHeroAbilityDef.h (Ability +0x3C) and NUISystem_CUIMiscThingsDef.h (TotalSpellsInPalettes +0x148).
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_NOINSTANTIATED
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_PASS22_GETDEF_INDEX_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_EXPRESSIONS
#define FABLE_RETAIL_CTCINVENTORYABILITIES_INITIALISE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CDefPointer.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCInventoryAbilities.h"
#include "engine/CHeroAbilityDef.h"
#include "engine/NUISystem_CUIMiscThingsDef.h"

#ifdef _MSC_VER
#pragma optimize("s", on)
#endif

inline const CDefPointer<const NUISystem::CUIMiscThingsDef> CTCInventoryAbilities::GetMiscThingsDef() const   // 0x005EE3B3
{
    long index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex("UI_MISC_THINGS_DEF", 1);
    CDefPointer<const NUISystem::CUIMiscThingsDef> def;
    CGameDefinitionManager::Get().GetDef(index, &def);
    return def;
}

void CTCInventoryAbilities::InitialiseAbilities()
{
    long count = GetDefinitionManager().GetNoInstantiatedDefsOfType("HERO_ABILITY");
    for (long i = 1; i < count; ++i) {
        CDefPointer<const CHeroAbilityDef> def;
        GetDefinitionManager().GetDef("HERO_ABILITY", i, &def);
        Abilities[def->Ability].second = def;
        ExperienceSpentOnAbilities[i] = 0;
    }
    CDefPointer<const NUISystem::CUIMiscThingsDef> misc = GetMiscThingsDef();
    unsigned long n = misc->TotalSpellsInPalettes;
    ReceivedAbilityOrder.resize(n, HERO_ABILITY_NULL);
}
