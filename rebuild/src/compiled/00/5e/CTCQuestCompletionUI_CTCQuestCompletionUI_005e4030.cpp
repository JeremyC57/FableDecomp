// CTCQuestCompletionUI::CTCQuestCompletionUI(CThing&) -- the component of a thing: closed, no quest, no texts; the hero may be sent to the guild
// Leaf: ??0CTCQuestCompletionUI@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005E4030, 420 bytes, `ret 4`. Class table: 0x0125589C (RTTI .?AVCTCQuestCompletionUI@@).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCBase::CTCBase 0x00686800, malloc 0x00BFEA0E (the list and the three maps), CWideString() 0x0099AED0, CCharString() 0x0099E4B0, CTCBase::AddToGlobalTCs 0x00686ED0.
#define FABLE_RETAIL_CTCBASE_ADDTOGLOBALTCS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_DRAW
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_DESCRIPTION
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_ACTIVATEREAL
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_GLOBALUPDATE
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_VSLOTS
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_LIFETIME
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCQuestCompletionUI.h"

CTCQuestCompletionUI::CTCQuestCompletionUI(CThing& thing)
    : CTCBase(thing), Active(false), ReallyActive(false), Quitting(false), WaitingForRegionLoad(false), WaitingForPlayerControl(false), Frame(0), FrameStartedBoastProcessing(-1),
      RenderedObjectDef(0), LastRenderTime(0.0), GoldReward(0), RenownReward(0), TargetGoldGained(0), InitialGold(0), TargetExperienceGained(0), InitialExperience(0),
      TargetRenownGained(0), InitialRenown(0), ExperienceGainedDisplayed(0.0f), RenownGainedDisplayed(0.0f), GoldGainedDisplayed(0.0f), PRenownText(0), PGoldText(0),
      PExperienceText(0), AccumFadeTime(0.0f), PFrame(0), PBlack(0), QuittingFadeOut(false), QuestCardDef(0), ExperienceCountingSound(0), GoldCountingSound(0),
      RenownCountingSound(0), CanTeleportToGuildMember(true)
{
    AddToGlobalTCs();
}
