#ifndef FABLE_ENGINE_NTCSCRIPTEDCONTROL_CACTIONTALKTOTHING_H
#define FABLE_ENGINE_NTCSCRIPTEDCONTROL_CACTIONTALKTOTHING_H
#include "engine/CTCScriptedControl.h"
#include "engine/CScriptThing.h"
#include "engine/NTCScriptedControl_CActionTalkBase.h"
namespace NTCScriptedControl {
class CActionTalkToThing : public CActionTalkBase {
public:
    CActionTalkToThing(CThing&, const char*, const char*, ETextGroupSelectionMethod, bool, bool, bool);
    CActionTalkToThing(CThing&, unsigned long, const char*, ETextGroupSelectionMethod, bool, bool, bool);
    CActionTalkToThing(CThing&, const char*, const char*, const CCharString&, const CCharString&, const CCharString&, bool, bool);
    virtual void Update();
    virtual void OnActivate();
    virtual CCharString GetActionName() const;
protected:
    virtual void DisplayText();
private:
    bool AddedDuringCutscene;
    bool AskingHeroQuestion;
    bool DisplayOverScreenFade;
    CCharString QuestionButton1;
    CCharString QuestionButton2;
    CCharString QuestionButton3;
};
}
FABLE_STATIC_ASSERT(sizeof(NTCScriptedControl::CActionTalkToThing) == 0xA0);
#endif
