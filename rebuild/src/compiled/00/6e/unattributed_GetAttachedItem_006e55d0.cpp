// 006e55d0 CScriptConversation::GetCurrentListener
// Leaf: ?GetCurrentListener@CScriptConversation@@AAEPAVCThing@@XZ
// Flags: none
#define FABLE_RETAIL_SCRIPT_CONVERSATION_PARTICIPANTS_INLINE_PASS31
#define FABLE_RETAIL_SCRIPT_CONVERSATION_UPDATE_PASS31
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CThing.h"
#include "engine/CScriptConversation.h"

// Fidelity: scaffolding, not retail. Retain the private inline owner as a pick-any copy.
namespace {
    typedef CThing* (CScriptConversation::*ParticipantQuery)();
    template<ParticipantQuery Query>
    struct ParticipantDefinition {
        static ParticipantQuery Address() { return Query; }
    };
    template struct ParticipantDefinition<&CScriptConversation::GetCurrentListener>;
}
