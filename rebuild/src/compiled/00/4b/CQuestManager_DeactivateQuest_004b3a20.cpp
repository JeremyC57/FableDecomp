// Leaf: ?DeactivateQuest@CQuestManager@@AAEXV?$CCountedPointer@VCActiveQuest@CQuestManager@@@@K@Z
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_SPEECH_SET_DTOR26
#define FABLE_RETAIL_QUEST_MANAGER_DEACTIVATE
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST_REGIONLOCK
#define FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST_REMOVE_NOINLINE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_QUADRIC_COPY_TO_PASS30
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_MEMBERS
#define FABLE_RETAIL_CPLAYERGUI_GETQUESTINFO
#define FABLE_RETAIL_CDRAWQUESTINFO_ORACLESYMBOLS
#define FABLE_RETAIL_QUEST_MANAGER_LIFECYCLE
#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE_CONTEXT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_SINGLETON_INLINE_DTOR
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CQUESTMANAGER_SECTIONNAMES_PASS29
#define FABLE_RETAIL_QUEST_SECTION_OVERFLOW_PASS29
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_TREE_ERASE_NOINLINE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_CWORLD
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


#include "engine/CPlayerGui.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#include "engine/CThingManager.h"
#include "engine/CCodeSectionManager.h"
#include "stlport/fable_algorithm.h"
namespace std {
template<> set<CCharString>::~set();
}

template<> void CCountedPointer<CCodeSectionManager>::Reset(CCodeSectionManager* value);
void CQuestManager::DeactivateQuest(CCountedPointer<CActiveQuest> quest,unsigned long reason)
{
    CActiveQuest* activeQuest = quest.Data;
    CCharString questName = activeQuest->QuestName;
    bool loadedResources = activeQuest->LoadedResources;
    CPlayerGui::Get().GetQuestInfo().RemoveElementsFromScript(activeQuest->ID);
    ClearQuestPersistScript(questName);
    if (activeQuest->PScript.Data) {
        CActiveQuest* previous = PQuestCurrentlyRunning;
        PQuestCurrentlyRunning = activeQuest;
        activeQuest->PScript->KillAllThreads();
        PQuestCurrentlyRunning = previous;
    }
    CCharString sectionName = activeQuest->QuestName;
    std::vector<CCharString>::iterator last = BetweenStartAndEndScreenQuests.end();
    std::vector<CCharString>::iterator it = std::find(BetweenStartAndEndScreenQuests.begin(),last,questName);
    if (it != last) {
        if (NumberOfQuestsBetweenStartAndFinishScreens > 0)
            --NumberOfQuestsBetweenStartAndFinishScreens;
        BetweenStartAndEndScreenQuests.erase(it);
    }
    ActiveQuests.remove(quest);
    quest.Reset(0);
    bool makeAvailable = true;
    if (reason & 2)
        makeAvailable = false;
    RemoveActiveQuestCardAndMakeAvailableAgain(questName,makeAvailable);
    if (!IsQuestActive(questName) && !(reason & 1)) {
        World->GetThingManager().DeleteThingsWithSectionName(sectionName);
        if (DayActive)
            World->GetThingManager().DeleteThingsWithSectionName(sectionName + "%" + CTCDayOrNightOnlySupport::DAY_ONLY_SUFFIX);
        if (NightActive)
            World->GetThingManager().DeleteThingsWithSectionName(sectionName + "%" + CTCDayOrNightOnlySupport::NIGHT_ONLY_SUFFIX);
        if (loadedResources) {
            std::set<CCharString> sections;
            for (std::list<CCountedPointer<CActiveQuest> >::iterator node=ActiveQuests.begin();node!=ActiveQuests.end();++node)
                sections.insert((*node)->QuestName);
            World->GetWorldMap().UpdateNavMaps(sections,CWorldMap::WAIT_FOR_LOAD);
        }
    }
    CCodeSectionManager& manager = CCodeSectionManager::Get();
    if (manager.IsSectionRegisteredLongName(questName)) {
        CCharString name = questName;
        manager.UnloadSection(manager.GetHandleFromLongName(name));
    }
}
