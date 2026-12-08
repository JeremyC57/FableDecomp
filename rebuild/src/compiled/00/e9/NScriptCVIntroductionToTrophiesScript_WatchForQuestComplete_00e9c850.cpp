// NScript::CV_IntroductionToTrophiesScript::WatchForQuestComplete() -- wait (one script frame at a time) until Briar Rose's trophy speech is
//   done or the hero attacked her, and a region-loaded message has arrived; then, unless the thread is terminating, mark the quest complete
// Leaf: ?WatchForQuestComplete@CV_IntroductionToTrophiesScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E9C850, 105 bytes.
// Identity: Ego_r.pdb + FableWin.pdb ?WatchForQuestComplete@CV_IntroductionToTrophiesScript@NScript@@QAEXXZ (tier 1b: bound by landed callers);
//   engine/CV_IntroductionToTrophiesScript.h already declares it.
// Callees: CCharString() 0x0099E4B0 / ~ 0x0099EAE0; CGameScriptInterface MsgOnRegionLoaded (slot 22, CCharString&) / NewScriptFrame (slot 7)
//   through Game +0x40; CScriptBase::IsActiveThreadTerminating 0x00CB7940.
// Layout (engine/CV_IntroductionToTrophiesScript.h): DoneBriarTrophySpeech +0x49, AttackedByHero +0x4a, QuestComplete +0x56.
// Shape: a local CCharString for the message's region name, then the script WAIT_UNTIL macro, then QuestComplete = true.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CV_IntroductionToTrophiesScript.h"
#include "engine/CGameScriptInterface.h"

void NScript::CV_IntroductionToTrophiesScript::WatchForQuestComplete()
{
    CCharString region;
    while (!((DoneBriarTrophySpeech || AttackedByHero) && Game->MsgOnRegionLoaded(region))) {   // WAIT_UNTIL(...)
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    QuestComplete = true;
}