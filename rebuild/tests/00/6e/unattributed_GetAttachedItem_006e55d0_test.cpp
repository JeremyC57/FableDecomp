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

bool CScriptConversation::IsValid() const {
    if (PeopleInConversation.empty()) return false;
    for (unsigned i=0; i<PeopleInConversation.size(); ++i) {
        const CIntelligentPointer<CThing>& person=PeopleInConversation[i];
        if (!person.Get() || person->IsDead()) return false;
    }
    return true;
}

#include <stdio.h>
#include <stdlib.h>
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseObject::CBaseObject() {}
CBaseObject::~CBaseObject() {}
void CBaseObject::Validate() const {}
void CClass::Save(CCharString&) { abort(); }
CCharString::CCharString():PStringData(0) {}
CCharString::~CCharString() {}
CCharString::CCharString(const CCharString& s):PStringData(s.PStringData) {}
class Participant : public CThing {
public:
    void SetDeceased(bool value) { Dead=value; }
};
static CBaseObject* values[3];
static const CBaseIntelligentPointer* slots[3];
static unsigned count, lookups;
CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    ++lookups;
    for (unsigned n=0;n<count;++n) if (slots[n]==this) return values[n];
    abort();
}
CBaseIntelligentPointer::CBaseIntelligentPointer() {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
static bool expected_valid;
static CBaseObject* expected_speaker;
static CBaseObject* expected_listener;
static unsigned expected_valid_lookups;
void CScriptConversation::FrameUpdate() {
    lookups=0;
    if (IsValid()!=expected_valid || lookups!=expected_valid_lookups) abort();
    if (GetCurrentSpeaker()!=expected_speaker || GetCurrentListener()!=expected_listener) abort();
}
int main() {
    Participant people[3];
    for(count=0;count<=3;++count) {
        CScriptConversation conv;
        CIntelligentPointer<CThing> ptr;
        for(unsigned i=0;i<count;++i)conv.PeopleInConversation.push_back(ptr);
        for(unsigned i=0;i<count;++i)slots[i]=&conv.PeopleInConversation[i];
        CScriptConversation::CConversationLine line;
        line.PersonSpeaking=0;line.PersonSpokenTo=-1;line.ShowSubtitle=false;
        conv.Conversation.push_back(line);
        unsigned combinations=1;
        for(unsigned i=0;i<count;++i)combinations*=3;
        for(unsigned combination=0;combination<combinations;++combination) {
            unsigned code=combination;expected_valid=count!=0;expected_valid_lookups=0;
            for(unsigned i=0;i<count;++i) {
                unsigned state=code%3;code/=3;
                values[i]=state==0?0:&people[i];people[i].SetDeceased(state==1);
                if(expected_valid) {
                    expected_valid_lookups+=state==0?1:2;
                    if(state!=2)expected_valid=false;
                }
            }
            conv.CurrentLine=-1;expected_speaker=expected_listener=0;conv.FrameUpdate();
            for(unsigned speaker=0;speaker<count;++speaker) {
                conv.CurrentLine=0;conv.Conversation[0].PersonSpeaking=speaker;expected_speaker=values[speaker];
                for(int listener=-1;listener<(int)count;++listener) {
                    conv.Conversation[0].PersonSpokenTo=listener;
                    expected_listener=listener<0?0:values[listener];
                    conv.FrameUpdate();
                }
            }
        }
    }
    puts("006e55d0_TEST PASS");return 0;
}
