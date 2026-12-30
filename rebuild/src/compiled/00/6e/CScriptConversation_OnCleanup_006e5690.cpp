// CScriptConversation::OnCleanup(bool stop_speech) -- lets every living speaker look where he wants again and, when asked, ends his speech
// Leaf: ?OnCleanup@CScriptConversation@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006E5690, `ret 4`.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, the LowerBound of the interface map 0x0040F020 (GetTC is expanded),
//   CTCTargetingBase::SetPScriptOverrideInterestingThing 0x007F5890, CTCTalk::StopCurrentSpeech 0x006E2E60.
#define FABLE_RETAIL_SCRIPT_CONVERSATION_UPDATE_PASS31
#define FABLE_RETAIL_CSCRIPTCONVERSATION_ONCLEANUP
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTCTARGETINGBASE_SCRIPTOVERRIDE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/CScriptConversation.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CTCTalk.h"
void CScriptConversation::OnCleanup(bool stop_speech)
{
    for (unsigned long i = 0; i < PeopleInConversation.size(); ++i) {
        if (IS_THING_ALIVE(PeopleInConversation[i])) {
            CTCTargetingBase* tc_targeting;
            if (PeopleInConversation[i]->GetTC(TCI_TARGETING, &tc_targeting))
                tc_targeting->SetPScriptOverrideInterestingThing(0);
            if (stop_speech) {
                CTCTalk* tc_talk;
                if (PeopleInConversation[i]->GetTC(TCI_TALK, &tc_talk))
                    tc_talk->StopCurrentSpeech();
            }
        }
    }
}
