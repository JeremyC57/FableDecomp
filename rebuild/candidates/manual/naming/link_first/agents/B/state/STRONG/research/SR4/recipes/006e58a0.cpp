// Leaf: ?AddLineToConversation@CScriptConversation@@QAEXABVCThing@@PBV2@ABVCCharString@@_N@Z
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
#define FABLE_RETAIL_CSCRIPTCONVERSATION_LINE_CTOR
#include "engine/CThing.h"
#include "engine/CScriptConversation.h"
#include "stlport/fable_algorithm.h"

void CScriptConversation::AddLineToConversation(const CThing& speaker, const CThing* listener, const CCharString& line, bool showSubtitle)
{
    std::vector<CIntelligentPointer<CThing> >::iterator it = std::find(PeopleInConversation.begin(), PeopleInConversation.end(), &speaker);
    if (it != PeopleInConversation.end()) {
        long speakerIndex = it - PeopleInConversation.begin();
        long listenerIndex = -1;
        if (listener && !listener->IsDead()) {
            std::vector<CIntelligentPointer<CThing> >::iterator found = std::find(PeopleInConversation.begin(), PeopleInConversation.end(), listener);
            if (found != PeopleInConversation.end())
                listenerIndex = found - PeopleInConversation.begin();
        }
        Conversation.push_back(CConversationLine(speakerIndex, listenerIndex, line, showSubtitle));
    }
}
