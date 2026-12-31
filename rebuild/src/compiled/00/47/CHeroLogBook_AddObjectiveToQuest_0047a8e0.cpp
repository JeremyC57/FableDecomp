// CHeroLogBook::AddObjectiveToQuest(ulong,ulong,const CCharString&) -- PDB00487960
// Leaf: ?AddObjectiveToQuest@CHeroLogBook@@QAE_NKKABVCCharString@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_SPRINTF
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CHEROLOGBOOK_QUEST_DESCS
#define FABLE_RETAIL_CHEROLOGBOOK_GIVENQUESTS
#define FABLE_RETAIL_CHEROLOGBOOK_ADDOBJECTIVETOQUEST
#include "engine/CHeroLogBook.h"

bool CHeroLogBook::AddObjectiveToQuest(unsigned long quest_id, unsigned long objective_id, const CCharString& description)
{
    CQuestObjectiveDesc objective;
    objective.QuestObjectiveCompleted = false;
    objective.SubObjectiveID = objective_id;
    if (description == "")
        objective.TextDescription = "This quest objective has no description!";
    else {
        objective.TextDescription.Sprintf("%d-", objective_id);
        objective.TextDescription += description;
    }
    for (unsigned long i = 0; i < GivenQuests.size(); ++i) {
        if (GivenQuests[i].ScriptID == quest_id) {
            GivenQuests[i].QuestSubObjectives.push_back(objective);
            break;
        }
    }
    return true;
}
