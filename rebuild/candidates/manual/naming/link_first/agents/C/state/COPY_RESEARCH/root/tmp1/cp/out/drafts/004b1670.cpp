// CQuestManager::AddAvailableQuestCardType(const CCharString& def_name, const CCharString& script_name, bool replayable) -- append
// {def_name, script_name, replayable, feat index -1} to AvailableQuestCardTypes (+0x58) unless a card with that def name is already
// there, and mark the quest cards for an update (+0x8F)
// Leaf: ?AddAvailableQuestCardType@CQuestManager@@QAEXABVCCharString@@0_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004B1670, length 168 bytes (176 with the padding), `ret 0Ch`.
// Callees: std::__find_if over list<CQuestManager::CQuestCard> with CIsQuestCardWithDefName @ 0x004B91F0, CCharString::CCharString()
// @ 0x0099E4B0 (x2), CCharString::operator= @ 0x0099EFB0 (x2), std::list<CQuestManager::CQuestCard>::insert @ 0x004B99E0,
// CCharString::~CCharString @ 0x0099EAE0 (x2).
// Identity: Ego_r.pdb 0x004B7300 and FableWin.pdb 0x01C56F70 hold this name. The catalog files the row under CGameScriptInterface; the row was
// CManager::AddQuestCardEntry (descriptive) before, on local models.
// Shape: find_if(begin(), end(), def-name-is) through the out-of-line STLport __find_if (__fastcall, iterator by hidden pointer, the 4-byte
// predicate by value on the stack, the empty tag by reference in edx); push_back = insert(end(), x).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY    // 0x00411570 in view, as in the home row of 0x004B91F0: without it the registers of __find_if differ
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
#define FABLE_RETAIL_CQUESTMANAGER_ADDAVAILABLEQUESTCARDTYPE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/CQuestManager.h"
#include "engine/CIsQuestCardWithDefName.h"

void CQuestManager::AddAvailableQuestCardType(const CCharString& def_name, const CCharString& script_name, bool replayable)
{
    if (std::find_if(AvailableQuestCardTypes.begin(), AvailableQuestCardTypes.end(), CIsQuestCardWithDefName(def_name)) == AvailableQuestCardTypes.end()) {
        CQuestCard card(def_name, script_name, replayable);
        AvailableQuestCardTypes.push_back(card);
        QuestCardsNeedUpdating = true;
    }
}
