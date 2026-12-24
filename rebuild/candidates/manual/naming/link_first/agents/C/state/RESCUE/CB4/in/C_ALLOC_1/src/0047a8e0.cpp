// CHeroLogBook::AddObjectiveToQuest(unsigned long, unsigned long, const CCharString&) -- builds the objective's text and adds it to the quest with the given id
// Leaf: ?AddObjectiveToQuest@CHeroLogBook@@QAE_NKKABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047A8E0, 272 bytes. Ego_r.pdb 0x00487960, FableWin.pdb 0x01A4D0E0.
// Callees: CCharString::Sprintf 0x0099F1F0, operator+= 0x0099F0A0, operator=(const char*) 0x0099EFE0, CBasicString<char>::operator==
//   0x004115A0, vector<CQuestObjectiveDesc>::_M_insert_overflow 0x0047C030 (push_back is expanded).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_SPRINTF
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CHEROLOGBOOK_GIVENQUESTS
#define FABLE_RETAIL_CHEROLOGBOOK_ADDOBJECTIVETOQUEST
#include "fable_string.h"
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
