// CQuestManager::IsRegionValidInRegionLockingMode(const CRegion& region) const -- true when a quest between its start and end screens claims the region, or when none of those quests claims any region; false otherwise (the second pass only takes each quest's region list)
// Leaf: ?IsRegionValidInRegionLockingMode@CQuestManager@@QBE_NABVCRegion@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004B01B0, 277 bytes, thiscall, `ret 4`.
// Identity: Ego_r.pdb / FableWin.pdb ?IsRegionValidInRegionLockingMode@CQuestManager@@QBE_NABVCRegion@@@Z; Ego_d.pdb quest_manager.obj record
//   (locals region; any_regions_specified; two `long i` loops each with pactive_quest; regions = the const reference to GetRegions()).
//   Only caller 0x004A3817 (the quest manager global 0x013B89FC, the world map's current region).
// Callees: CQuestManager::GetActiveQuestFromScriptName 0x004AF5B0 (same TU, body below -- its landed text), std::__find<const CRegion* const*,
//   const CRegion*> 0x004B74E0 (from the expanded ContainsRegion; the body of stlport/fable_algorithm.h), malloc / memmove / free 0x00BFEA0E / 0x00BFEAE6 /
//   0x00BFEA14 (the inline by-value GetRegions copy, kept alive by the `regions` reference and destroyed at the block end).
// Shape: Ego_d's `long i` loops (compared unsigned against size(), retail `jb`). Retail strength-reduces the first loop's element address
//   into ebx with the vector start read once (0x004B01D5 / 0x004B0226) and keeps i in a frame word: VC7.1 does that only with the
//   same-TU body of GetActiveQuestFromScriptName visible (it then knows the lookup writes no memory). Ego_d defines that body before
//   the row; the old draft's pointer-iterator loop (283v277) is not the source.
// Fidelity: `regions` is never read in retail's code: Ego_d records it (and a nested `long r` loop with `const CRegion* pregion`, a debug
//   walk that compiles to nothing in the release build and is omitted); the reference keeps the GetRegions() copy alive to the block end.
// Headers: overlay FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST_REGIONLOCK (the region helpers on the full CActiveQuest record of
//   ACTIVEQUEST + the row's declaration), with the landed 0x004AF5B0 opt-in set (LOADGAMESTATE / ACTIVEQUEST / SAVEGAMESTATE layout).
// Unit: four functions of quest_manager.cpp in the order of their addresses in Fable.exe: GetActiveQuestFromScriptName 0x004AF5B0,
//   ContainsRegion 0x004AFD80, which the two after it expand, IsActiveQuestInRegion 0x004AFDD0 and this one. The files of the other three
//   include this one.
// Inline-budget: none. FABLE_RETAIL_STLP_FIND_NOINLINE_BODY brings STLport's body of std::__find 0x004B74E0 into sight, as 0x004AFD80 and 0x004AFDD0 had it.
//   Its __declspec(noinline) does nothing here: without the keyword every function of this file has the same bytes. With a declaration alone
//   ContainsRegion, IsActiveQuestInRegion and this function have 43, 83 and 262 bytes for 41, 72 and 277.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_ISACTIVEQUESTINREGION
#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST_REGIONLOCK
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST_CONTAINSREGION
#define FABLE_RETAIL_CQUESTMANAGER_SAVEGAMESTATE
#define FABLE_RETAIL_CQUESTMANAGER_GETACTIVEQUESTFROMSCRIPTNAME
#include "fable_string.h"
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/CQuestManager.h"

// 0x004AF5B0. Its body tells the compiler that the lookup writes no memory, so the start of the quest list stays the same in the loops of
// IsRegionValidInRegionLockingMode (Fable.exe keeps the element address in ebx).
CQuestManager::CActiveQuest* CQuestManager::GetActiveQuestFromScriptName(const CCharString& script_name) const
{
    for (std::list<CCountedPointer<CActiveQuest> >::const_iterator it = ActiveQuests.begin(); it != ActiveQuests.end(); ++it) {
        CActiveQuest* pactive_quest = it->Data;
        if (pactive_quest->QuestName == script_name)
            return pactive_quest;
    }
    return 0;
}

// 0x004AFD80
bool CQuestManager::CActiveQuest::ContainsRegion(const CRegion& region) const
{
    return std::find(Regions.begin(), Regions.end(), &region) != Regions.end() ? true : false;
}

// 0x004AFDD0
bool CQuestManager::IsActiveQuestInRegion(const CRegion& region) const
{
    for (std::list<CCountedPointer<CActiveQuest> >::const_iterator it = ActiveQuests.begin(); it != ActiveQuests.end(); ++it) {
        const CActiveQuest& active_quest = *it->Data;
        if (active_quest.ContainsRegion(region))
            return true;
    }
    return false;
}

bool CQuestManager::IsRegionValidInRegionLockingMode(const CRegion& region) const
{
    bool any_regions_specified = false;
    for (long i = 0; i < BetweenStartAndEndScreenQuests.size(); ++i) {
        CActiveQuest* pactive_quest = GetActiveQuestFromScriptName(BetweenStartAndEndScreenQuests[i]);
        if (pactive_quest) {
            if (pactive_quest->ContainsRegion(region))
                return true;
            if (pactive_quest->ContainsAnyRegions())
                any_regions_specified = true;
        }
    }
    if (!any_regions_specified)
        return true;
    for (long i = 0; i < BetweenStartAndEndScreenQuests.size(); ++i) {
        CActiveQuest* pactive_quest = GetActiveQuestFromScriptName(BetweenStartAndEndScreenQuests[i]);
        if (pactive_quest) {
            const std::vector<const CRegion*>& regions = pactive_quest->GetRegions();
        }
    }
    return false;
}