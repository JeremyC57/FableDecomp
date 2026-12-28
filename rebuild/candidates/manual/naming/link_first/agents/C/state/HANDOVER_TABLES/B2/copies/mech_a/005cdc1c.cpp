// CTCInventoryStats::Copy(const CTCBase& other) -- copies another stats inventory: the base inventory and the screen base unless a hero
//   swap is in progress, then re-caches the owner's hero-experience (TC 0x68) and hero-stats (TC 4) components
// Leaf: ?Copy@CTCInventoryStats@@UAEXABVCTCBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005CDC1C, 175 bytes, `ret 4`; frame-pointer size TU. Callees: NInventory::CTCInventoryBase::Copy
//   0x005BFB96 and NHeroInformationScreens::CBase::Copy 0x0066E7A6 (an empty `ret 4`), both skipped while 0x013B8A88 is set; the
//   inline PeekTC (std::bitset::test 0x00410DE0, the const CVectorMap LowerBound 0x004365B0) twice.
// Port (agent DEF45, 2026-12-07, the 0x005CD2FE destructor's vftable, slot 12): onto engine/CTCInventoryStats.h with the complete-method
//   NInventory_CTCInventoryBase.h set and NHeroInformationScreens_CBase.h ORIGINAL_MEMBERS_PASS22 (Ego_r + FableWin QAE Copy(const CBase&)).
//   The screen base is reached through a pointer conversion inside the branch: retail's null-checked `neg ; sbb ; and` adjust, with the
//   argument load after `mov ebx,ecx`. Was the row-local model with ?Copy@CTCInventoryStats@@UAEXPBUCTCInventoryBase@@@Z and the made-up
//   ?Copy@CTCInventoryBase@@UAEXPBU1@@Z / ?Copy@CBase@NHeroInformationScreens@@UAEXPBV12@@Z binders. The HasTC / LowerBound pick-any copies
//   are the HEAD object's (F44-1), unchanged.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CTCINVENTORYBASE_MENUDISPLAYLISTS
#define FABLE_RETAIL_CTCINVENTORYBASE_SERIALISED_PASS27
#define FABLE_RETAIL_CTCINVENTORYBASE_PDEF
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_GETPDEF_INLINE
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryStats.h"
namespace NThingManager { extern bool HeroSwapInProgress; }
void CTCInventoryStats::Copy(const CTCBase& other)
{
    if (!NThingManager::HeroSwapInProgress) {
        NInventory::CTCInventoryBase::Copy(other);
        const NHeroInformationScreens::CBase* screen = static_cast<const CTCInventoryStats*>(&other);
        NHeroInformationScreens::CBase::Copy(*screen);
    }
    GetParentThing().PeekTC(TCI_HERO_EXPERIENCE, &pTCHeroExperience);
    GetParentThing().PeekTC(TCI_HERO_STATS, &pTCHeroStats);
}

#ifdef _MSC_VER
#pragma optimize("", on)   // mode at the end of the file = mode of the template copies: speed
#endif
