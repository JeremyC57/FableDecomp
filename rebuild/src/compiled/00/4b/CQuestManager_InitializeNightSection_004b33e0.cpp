// CQuestManager::ActivateNightQuest() -- entering the night: collect every "NightOnly" section of the current load-section set and have the world map load the things in them, then mark the night active
// Leaf: ?ActivateNightQuest@CQuestManager@@QAEXXZ
// NF539 (2026-11-30; item 5, NF538 REGISTERED_OVER_PDB lead): the registered descriptive self ?InitializeNightSection@CQuestManager@@QAEXXZ
//   respelled to Ego_r.pdb / FableWin.pdb ?ActivateNightQuest@CQuestManager@@QAEXXZ. Second source: the body loads (CWorldMap::LoadThingsWithSectionNames) the things of the
//   "NightOnly" sections (CTCDayOrNightOnlySupport suffix string) and sets the NightActive flag the Activate/Deactivate pair keys on;
//   Ego_r quest_manager.obj #93 (the four Activate/Deactivate Day/Night bodies follow OnQuestStartScreenDisplayed #90 = retail
//   0x004B2FE0 in the same order, Activate 589 / Deactivate 465 B in Ego_r v 499 / 379 here).
// Retail 0x004B33E0, 499 bytes. The twin of the landed CQuestManager::UninitializeNightSection (0x004B3260 is the
// day one) and of 0x004B3060 / 0x004B33E0: malloc 0x00BFEA0E / free 0x00BFEA14 (each set's header node), the set erase
// 0x004ABA70, set insert 0x004AC380 (pair<iterator,bool> result discarded), CQuestManager::GetActiveQuestSectionNames
// 0x004B2CA0, GetDayOrNightOnlyStringFromFullSectionName 0x004AF350 (on the node's value itself, no copy),
// ~CCharString 0x0099EAE0, Compare 0x00411570 (the landed body, auto_inline(off)), the world's GetWorldMap (slot 12,
// +0x30), CWorldMap::LoadThingsWithSectionNames 0x00500EB0 (its two arguments are pushed before the vcall).
// Globals: CTCDayOrNightOnlySupport::NIGHT_ONLY_SUFFIX 0x013BAC1C "NightOnly".
// Layout: engine/CQuestManager.h is the PDB layout (World +0xD8, DayActive +0xE8); retail sits 0x5C lower after its
// narrower STLport containers (World +0x7C, DayActive +0x8C, NightActive +0x8D), hence the landed local model.
// Shape: two local STLport set<CCharString> (the landed set model): the load sections, walked with the inline
// _M_increment, and the NightOnly subset handed to the world map; the CCharString equality is the landed nested-inline
// operator== (SameText), whose `xor al,al ; mov bl,al` keeps `this` spilled and reloaded after the loop.
// Layout (supersedes any local-model note above): engine/CQuestManager.h now has the retail STLport 4.6 offsets, so the data
//   members come from the shared header; the class below keeps only the declarations this body needs.
// Name fix (agentNF26, 2026-11-12, FAM09 follow-up): the suffix globals are the public static consts of CTCDayOrNightOnlySupport (Ego_r.pdb +
//   FableWin.pdb `dynamic initializer for 'CTCDayOrNightOnlySupport::...'', initializers landed by agentFAM09; Anniv360 @@2VCCharString@@B):
//   0x013BAC1C CTCDayOrNightOnlySupport::NIGHT_ONLY_SUFFIX ("NightOnly", initializer 0x0121E5E0), was g_NightOnlySuffix.
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27   // the copy of _Rb_global<bool>::_M_increment equals 0x004292C0
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY           // _Rb_tree<CCharString>::_M_erase 0x004ABA70
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY    // _Rb_tree<CCharString>::insert_unique 0x004AC380
#define CQuestManager CQuestManagerDonor
#include "engine/CQuestManager.h"
#undef CQuestManager
// LF7 (link-first, Compare_00411570 family): the local CBasicString / CCharStringData / CCharString model and the made-up same-TU strong stand-in
//   `long __fastcall Compare_00411570(const char*, const char*)` are replaced by the shared fable_string.h; the comparison calls
//   ?Compare@?$CBasicString@D@@KIJPBD0@Z, the PDB name of 0x00411570 (the landed home), whose body stays visible through FABLE_RETAIL_CBASICSTRING_COMPARE_BODY (the 0x00D21B40 form) as a pick-any copy identical to the home.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#include "fable_string.h"
#include "stlport/fable_map.h"
class CTCDayOrNightOnlySupport { public:                   // the day/night-only suffix statics (class key V, both PDBs)
    static const CCharString NIGHT_ONLY_SUFFIX;   // 0x013BAC1C ?NIGHT_ONLY_SUFFIX@CTCDayOrNightOnlySupport@@2VCCharString@@B "NightOnly"
};
// P4A round 24 (CWorldMap unit): the world-map call takes the PDB spelling, Ego_r.pdb / FableWin.pdb
//   ?LoadThingsWithSectionNames@CWorldMap@@QAEXABV?$set@VCCharString@@U?$less@VCCharString@@@std@@V?$allocator@VCCharString@@@3@@std@@W4ELoadType@1@@Z
//   (the self row 0x00500EB0; was ...ABUCSectionSet@@_N@Z): the set parameter is STLport set<CCharString> and the second argument the nested CWorldMap::ELoadType (WAIT_FOR_LOAD = 0, the retail `push 0`).
class CWorldMap { public:
    enum ELoadType { WAIT_FOR_LOAD = 0, DONT_WAIT_FOR_LOAD = 1 };
    void LoadThingsWithSectionNames(const std::set<CCharString, std::less<CCharString>, std::allocator<CCharString> >& sections, ELoadType loadType);   // 0x00500EB0
};
class CWorld { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual CWorldMap* GetWorldMap();                // slot 12 (+0x30)
};
class CQuestManager : public CQuestManagerDonor {
 public:
    void GetActiveQuestSectionNames(std::set<CCharString>& names) const;   // 0x004B2CA0
    CCharString GetDayOrNightOnlyStringFromFullSectionName(const CCharString& section) const;   // 0x004AF350
    void ActivateNightQuest();
};

void CQuestManager::ActivateNightQuest()
{
    if (NightActive)
        return;
    NightActive = true;
    std::set<CCharString> sections;
    GetActiveQuestSectionNames(sections);
    std::set<CCharString> nightSections;
    for (std::set<CCharString>::iterator it = sections.begin(); it != sections.end(); ++it) {
        bool nightOnly = GetDayOrNightOnlyStringFromFullSectionName(*it) == CTCDayOrNightOnlySupport::NIGHT_ONLY_SUFFIX;
        if (nightOnly)
            nightSections.insert(*it);
    }
    World->GetWorldMap()->LoadThingsWithSectionNames(
        nightSections, CWorldMap::WAIT_FOR_LOAD);
}