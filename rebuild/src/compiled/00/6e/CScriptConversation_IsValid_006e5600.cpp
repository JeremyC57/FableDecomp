// 006e5600 CScriptConversation::IsValid
// Leaf: ?IsValid@CScriptConversation@@ABE_NXZ
// Flags: none
#define FABLE_RETAIL_SCRIPT_CONVERSATION_UPDATE_PASS31
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CThing.h"
#include "engine/CScriptConversation.h"
bool CScriptConversation::IsValid() const {
    if (PeopleInConversation.empty()) return false;
    for (unsigned i=0; i<PeopleInConversation.size(); ++i) {
        const CIntelligentPointer<CThing>& person=PeopleInConversation[i];
        if (!person.Get() || person->IsDead()) return false;
    }
    return true;
}
