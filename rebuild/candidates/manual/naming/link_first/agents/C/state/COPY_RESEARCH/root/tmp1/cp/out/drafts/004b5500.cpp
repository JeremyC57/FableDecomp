#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_COUNT_FIRST       // CVectorMap<CCharString, CPersistInfo>::LowerBound 0x004B97D0
// Inline-budget: FABLE_RETAIL_CQUESTMANAGER_ACTIVATEQUESTINFO_RANGE_CALLS (noinline, engine/CQuestManager.h) -- vector<CActivateQuestInfo>::_M_insert_overflow
//   0x004BB2E0 calls the range helpers 0x004B8190 and 0x004B81D0; without it that copy expands them.
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVATEQUESTINFO_RANGE_CALLS
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVATEQUEST
// Leaf: ?LoadGameState@CQuestManager@@QAEXAAVCStringParser@@@Z
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CQUESTMANAGER_SECTIONNAMES_PASS29
#define FABLE_RETAIL_QUEST_SECTION_OVERFLOW_PASS29
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_TREE_ERASE_NOINLINE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CWORLD_GAMESCRIPTINTERFACE
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_CSCRIPTINFO_ACCESSORS
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST
#define FABLE_RETAIL_CQUESTMANAGER_SAVEGAMESTATE
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVATEMULTIPLEQUESTS
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVATEQUESTS
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_LOADTHINGSWITHSECTIONNAMES
#define FABLE_RETAIL_CWORLDMAP_UPDATENAVMAPS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CSTRINGPARSER_READASUHUGE
#define FABLE_RETAIL_CSTRINGPARSER_READQUOTED
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE

#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CWorld.h"
#include "engine/CScriptInfo.h"
#include "engine/CScriptBase.h"
#include "engine/CScriptDataBase.h"
#include "engine/CMessageEventManager.h"
#include "engine/CTBaseSingleton.h"
#include "engine/CQuestManager.h"
#include "engine/CWorldMap.h"

#include "engine/CTCDayOrNightOnlySupport.h"
#include "engine/CCodeSectionManager.h"
namespace std { template<> inline 
#ifdef _MSC_VER
__declspec(noinline)
#else
__attribute__((noinline))
#endif
 void vector<CQuestManager::CActivateQuestInfo, allocator<CQuestManager::CActivateQuestInfo> >::push_back(const CQuestManager::CActivateQuestInfo& x) { if(this->_M_finish!=this->_M_end_of_storage._M_data) { _Construct(this->_M_finish,x); ++this->_M_finish; } else _M_insert_overflow(this->_M_finish,x,_IsPODType(),1,true); } }
void CQuestManager::LoadResourcesForQuests(const CArray<CCharString>& quests)
{
    std::set<CCharString> sections;
    for (unsigned int i = 0; i < quests.size(); ++i) {
        const CCharString& section = quests[i];
        sections.insert(section);
        if (DayActive) {
            CCharString day_name = section + "%" + CTCDayOrNightOnlySupport::DAY_ONLY_SUFFIX;
            sections.insert(day_name);
        }
        if (NightActive) {
            CCharString night_name = section + "%" + CTCDayOrNightOnlySupport::NIGHT_ONLY_SUFFIX;
            sections.insert(night_name);
        }
    }
    World->GetWorldMap().LoadThingsWithSectionNames(sections, CWorldMap::WAIT_FOR_LOAD);
    World->GetWorldMap().UpdateNavMaps(sections, CWorldMap::WAIT_FOR_LOAD);
}

// Existing retail configuration switch at 01375454.
extern bool g_QuestScriptsEnabled;

void CQuestManager::ActivateQuests(const CArray<CActivateQuestInfo>& quests)
{
    CArray<CCharString> quests_to_load_resources_for;
    unsigned int i = 0;
    while (i < quests.size()) {
        const CActivateQuestInfo& info = quests[i];
        if (!IsQuestActive(info.QuestName) &&
            QuestsWithResourcesLoadedThatAreNotActivated.find(info.QuestName) == QuestsWithResourcesLoadedThatAreNotActivated.end()) {
            if (info.LoadResources) {
                quests_to_load_resources_for.push_back(info.QuestName);
                QuestsWithResourcesLoadedThatAreNotActivated.insert(info.QuestName);
            }
            CCodeSectionManager& sections = CCodeSectionManager::Get();
            if (sections.IsSectionRegisteredLongName(info.QuestName)) {
                sections.LoadSectionLongName(info.QuestName);
            }
        }
        ++i;
    }
    if (!quests_to_load_resources_for.empty())
        LoadResourcesForQuests(quests_to_load_resources_for);
    unsigned int j = 0;
    while (j < quests.size()) {
        const CActivateQuestInfo& info = quests[j];
        if (!IsQuestActive(info.QuestName)) {
            const CCharString* persist_script = RuntimeQuestPersistence.GetQuestScriptPersistScript(info.QuestName);
            if (info.PScriptInfo && g_QuestScriptsEnabled) {
                long id = AllocateQuestID();
                CScriptDataBase* script_data = 0;
                CScriptDataBase* master_data;
                if (info.PScriptInfo->IsMasterScript()) {
                    script_data = info.PScriptInfo->GetMasterScriptDataAllocFunc()();
                    script_data->Init();
                    master_data = script_data;
                    LoadMasterScriptDataFromGameState(*script_data, info.QuestName);
                }
                else
                    master_data = GetMasterScriptDataForScript(*info.PScriptInfo);
                CScriptBase* script = info.PScriptInfo->GetAllocFunc()(master_data, (CGameScriptInterfaceBase&)World->GetGameScriptInterface());
                CCountedPointer<CActiveQuest> quest(new CActiveQuest(id, info.QuestName, *info.PScriptInfo, script, script_data, info.LoadResources));
                ActiveQuests.push_back(quest);
                QuestsWithResourcesLoadedThatAreNotActivated.erase(info.QuestName);
                script->Activate();
                if (persist_script)
                    quest->LoadFromGameState(*persist_script);
                World->PMessageEventManager_Data->AddMessage(MESSAGE_EVENT_QUEST_ACCEPTED, 50, C3DVector(0.0f, 0.0f, 0.0f), 0, 0, 0.0f, 0.0f,
                                                           GetIndexFromRegisteredQuest(info.QuestName));
            }
            else {
                long id = AllocateQuestID();
                CCountedPointer<CActiveQuest> quest(new CActiveQuest(id, info.QuestName, info.LoadResources));
                ActiveQuests.push_back(quest);
                QuestsWithResourcesLoadedThatAreNotActivated.erase(info.QuestName);
                if (persist_script)
                    quest->LoadFromGameState(*persist_script);
            }
        }
        ++j;
    }
}

#include "engine/CScriptInfoManager.h"
#include "engine/NProgressDisplay.h"

bool CQuestManager::ActivateMultipleQuests(const CArray<CCharString>& quest_names, bool game_script, bool load_resources)
{
    CArray<CActivateQuestInfo> quests;
    bool activated = false;
    for (unsigned int i = 0; i < quest_names.size(); ++i) {
        {
            CCharString text("QuestManager: Activate Quest", -1);
            NProgressDisplay::DisplayProgress(text, -1.0f, false, false);
        }
        const CCharString& name = quest_names[i];
        if (IsQuestRegistered(name)) {
            const CScriptInfo* info = ScriptInfoManager->GetPScriptInfo(name);
            if (info) {
                quests.push_back(CActivateQuestInfo(name, info, game_script, load_resources));
                activated = true;
            }
            else {
                quests.push_back(CActivateQuestInfo(name, 0, game_script, load_resources));
                activated = true;
            }
        }
    }
    ActivateQuests(quests);
    return activated;
}
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingManager.h"
#include "engine/CWorld.h"
#include "engine/CStringParser.h"
#include "engine/CQuestManager.h"

// STLport 4.6 _list.c: _List_base::clear is a non-inline member defined out of class; retail calls one instantiation per
// element type. Declared-only explicit specializations keep the calls out of line.
template <> void std::_List_base<CIntelligentPointer<CThing>, std::allocator<CIntelligentPointer<CThing> > >::clear();
template <> void std::_List_base<std::pair<CCharString, unsigned long>, std::allocator<std::pair<CCharString, unsigned long> > >::clear();
template <> void std::_List_base<CQuestManager::CQuestCard, std::allocator<CQuestManager::CQuestCard> >::clear();
template <> void std::_List_base<CQuestManager::CBoast, std::allocator<CQuestManager::CBoast> >::clear();

bool CQuestManager::ActivateQuest(const CCharString& quest_name, bool flag, bool load_resources)
{
    CArray<CCharString> quests;
    quests.push_back(quest_name);
    return ActivateMultipleQuests(quests, flag, load_resources);
}
void CQuestManager::LoadGameState(CStringParser& parser)
{
    ActiveQuestCards.clear();
    CompletedQuestCards.clear();
    CreatureGenerationDisabledQuests.clear();
    BetweenStartAndEndScreenQuests.clear();
    PendingQuestsToDeactivate.clear();
    Boasts.clear();
    AcceptedBoasts.clear();
    FrameBoastsLastUpdated = CWorld::GetFrame();
    AvailableQuestCardTypes.clear();
    QuestCardsNeedUpdating = false;

    if (parser.SkipPastString("START_QUEST_CARDS")) {
        parser.SkipWhitespace();
        CCharString name = parser.ReadAsString();
        while (name != "END_QUEST_CARDS") {
            parser.SkipWhitespace();
            parser.SkipPastNextItemIfIs(",");
            parser.SkipWhitespace();
            if (name == "OBJECT_FEAT_CARD_DUMMY") {
                CCharString def_name;
                parser.ReadNextItemAsQuotedString(def_name);
                parser.SkipWhitespace();
                parser.SkipPastNextItemIfIs(",");
                parser.SkipWhitespace();
                CCharString script_name;
                parser.ReadNextItemAsQuotedString(script_name);
                parser.SkipWhitespace();
                parser.SkipPastNextItemIfIs(",");
                parser.SkipWhitespace();
                long feat_index = parser.ReadAsInteger();
                AvailableQuestCardTypes.push_back(CQuestCard(def_name, script_name, feat_index));
            } else {
                CCharString script_name = parser.ReadAsString();
                parser.SkipWhitespace();
                parser.SkipPastNextItemIfIs(",");
                parser.SkipWhitespace();
                AvailableQuestCardTypes.push_back(CQuestCard(name, script_name, parser.ReadAsInteger() > 0));
            }
            parser.SkipWhitespace();
            name = parser.ReadAsString();
        }
    }

    if (parser.SkipPastString("START_ACTIVE_QUEST_CARDS")) {
        parser.SkipWhitespace();
        unsigned __int64 uid;
        while ((uid = parser.ReadAsUHUGE()) > 0) {
            parser.SkipWhitespace();
            unsigned __int64 remapped = World->GetThingManager().RemapUIDForSerialisation(false, true, 0, uid);
            CThing* thing = World->GetThingManager().GetPThingWithUID(remapped);
            if (thing && !thing->IsDead()) {
                thing->SetInLimbo(true);
                ActiveQuestCards.push_back(CIntelligentPointer<CThing>(thing));
            }
            parser.SkipWhitespace();
        }
    }

    if (parser.SkipPastString("START_SAVED_QUESTS")) {
        CCharString text = parser.ReadAsStringUntilString("END_SAVED_QUESTS");
        RuntimeQuestPersistence.LoadFromGameStateScript(text);
        parser.SkipPastString("END_SAVED_QUESTS");
    }

    if (parser.SkipPastString("START_ACTIVE_QUESTS")) {
        CArray<CCharString> names;
        parser.SkipWhitespace();
        CCharString name = parser.ReadAsStringUntilWhitespace();
        while (name != "END_ACTIVE_QUESTS") {
            names.push_back(name);
            parser.SkipWhitespace();
            name = parser.ReadAsStringUntilWhitespace();
        }
        if (names.size() != 0)
            ActivateMultipleQuests(names, false, true);
    }

    if (parser.SkipPastString("START_COMPLETED_QUESTS")) {
        parser.SkipWhitespace();
        unsigned __int64 uid;
        while ((uid = parser.ReadAsUHUGE()) > 0) {
            parser.SkipWhitespace();
            unsigned __int64 remapped = World->GetThingManager().RemapUIDForSerialisation(false, true, 0, uid);
            CThing* thing = World->GetThingManager().GetPThingWithUID(remapped);
            if (thing && !thing->IsDead()) {
                thing->SetInLimbo(true);
                CompletedQuestCards.push_back(CIntelligentPointer<CThing>(thing));
            }
            parser.SkipWhitespace();
        }
    }

    if (parser.SkipPastString("START_CG_DISABLED_QUESTS")) {
        parser.SkipWhitespace();
        CCharString name = parser.ReadAsStringUntilWhitespace();
        while (name != "END_CG_DISABLED_QUESTS") {
            CreatureGenerationDisabledQuests.push_back(name);
            parser.SkipWhitespace();
            name = parser.ReadAsStringUntilWhitespace();
        }
    }

    if (parser.SkipPastString("BETWEEN_START_AND_END_SCREEN_QUESTS")) {
        parser.SkipWhitespace();
        CCharString name = parser.ReadAsStringUntilWhitespace();
        while (name != "END_BETWEEN_START_AND_END_SCREEN_QUESTS") {
            BetweenStartAndEndScreenQuests.push_back(name);
            parser.SkipWhitespace();
            name = parser.ReadAsStringUntilWhitespace();
        }
    }

    if (parser.SkipPastString("NumberOfQuestsBetweenStartAndFinishScreens")) {
        parser.SkipWhitespace();
        NumberOfQuestsBetweenStartAndFinishScreens = parser.ReadAsInteger();
    }
}