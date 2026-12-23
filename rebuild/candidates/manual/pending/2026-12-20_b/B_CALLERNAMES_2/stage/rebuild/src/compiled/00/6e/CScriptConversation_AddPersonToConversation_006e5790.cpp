// Leaf: ?AddPersonToConversation@CScriptConversation@@QAEXAAVCThing@@@Z
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_SCRIPT_CONVERSATION_UPDATE_PASS31
#define FABLE_RETAIL_CSCRIPTCONVERSATION_ADDTOCONVERSATION
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE
#include "engine/CThing.h"
#include "engine/CScriptConversation.h"
#include "stlport/fable_algorithm.h"

void CScriptConversation::AddPersonToConversation(CThing& person)
{
    std::vector<CIntelligentPointer<CThing> >::iterator end = PeopleInConversation.end();
    if (std::find(PeopleInConversation.begin(), end, &person) == end)
        PeopleInConversation.push_back(CIntelligentPointer<CThing>(&person));
}
