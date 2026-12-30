// NInventory::CTCInventoryBase::GetPrerequisitesString(CTCQuestCard*) -- per renown prerequisite of the card's def, "Renown: <n> (Current level <hero renown>)"
// Leaf: ?GetPrerequisitesString@CTCInventoryBase@NInventory@@IAE?AVCWideString@@PAVCTCQuestCard@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BE3B1, frame-pointer size TU; protected in Ego_r.pdb and FableWin.pdb (tc_inventory_base.cpp, lines 3275-3313).
// Layout: CQuestCardDef::Prerequisites (map<EQuestCardPrerequisite, long>) +0x5C; CTCHeroStats::RenownLevel +0x70.
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET_EMPTY
#define FABLE_RETAIL_STLP_MAP_EMPTY
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CTCHEROSTATS_GETRENOWNLEVEL
#define FABLE_RETAIL_GFINTTOWIDESTRING_DECL_ONLY_PASS29
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCQUESTCARD
#define FABLE_RETAIL_CTCQUESTCARD_ACCESSORS
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
#include "engine/CMainGameComponent.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/GFIntToWideString.h"
#include "engine/CTCHeroStats.h"
#include "engine/CQuestCardDef.h"
#include "engine/CTCQuestCard.h"
#include "engine/NInventory_CTCInventoryBase.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif

CWideString NInventory::CTCInventoryBase::GetPrerequisitesString(CTCQuestCard* ptc_quest)
{
    CWideString result = CWideString::CreateFromCharString("");
    if (!ptc_quest->GetPDef()->Prerequisites.empty()) {
        for (std::map<EQuestCardPrerequisite, long>::const_iterator it = ptc_quest->GetPDef()->Prerequisites.begin(); it != ptc_quest->GetPDef()->Prerequisites.end(); ++it) {
            if ((*it).first == QUEST_PREREQUISITE_RENOWN) {
                result += CMainGameComponent::Get()->GetTextBank().GetTextBySymbol("TEXT_GUI_MENU_RENOWN") + CWideString(L": ") + GFIntToWideString((*it).second) + CWideString(L" ");
                CTCHeroStats* stats;
                if (GetParentThing().GetTC(&stats) && stats)
                    result += CWideString(L"(") + CMainGameComponent::Get()->GetTextBank().GetTextBySymbol("TEXT_GUI_MENU_CURRENT_LEVEL") + GFIntToWideString(stats->GetRenownLevel()) + CWideString(L")\n\n");
            }
        }
    }
    return result;
}
#ifdef _MSC_VER
#pragma optimize("", on)   // the mode at the end of the file is the mode of the template copies: 0x004B6B30 and 0x004B7D40 are speed code
#endif
