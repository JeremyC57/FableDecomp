// NScript::CQ_EndGameScript::CheckGuildEntering() -- quest thread: wait until the quest start has been screened, wait until the hero guild's
//   inside region is loaded, then mark the guild's main map unusable and stop the hero guide showing quest cards
// Leaf: ?CheckGuildEntering@CQ_EndGameScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D27C00, plain `ret`.
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940, CCharString(const char*, long) 0x0099EBF0, ~CCharString 0x0099EAE0,
//   ~CScriptThing 0x004AA840 (out of line); through Game (+0x40) NewScriptFrame, IsRegionLoaded, GetThingWithScriptName, SetThingAsUsable,
//   SetHeroGuideToShowQuestCardsWhenSpokenTo. Strings: "HeroGuildComplexInside" 0x01238FCC, "MainGuildMap" 0x01291BBC.
// Identity (LF21; was ?EndMission@CV_ChapelOfEvilScript@@QAEXXZ, a made-up name shared with 0x00DE1770): Ego_r.pdb + FableWin.pdb
//   ?CheckGuildEntering@CQ_EndGameScript@NScript@@QAEXXZ. The landed CQ_EndGameScript::Main 0x00D27460 spawns this thread (the function
//   address at 0x00D2787C) and binds this exact spelling here (curbind, current sha); both PDBs place CheckGuildEntering at this position of
//   register_scripts.obj (RP1 pdb_order); the flag it waits on is retail +0x51, the Ego_r.pdb member QuestStartScreened of
//   CQ_EndGameScript (UndeadBar +0x48, GuiCounter +0x4C, flags +0x50..+0x54). Symbol map: the same name (CAND, cdxr).
// Shape: two script wait loops, each followed by the `if (IsActiveThreadTerminating()) return;` macro. Class model: the shared
//   engine/CQ_EndGameScript.h over engine/CLevelScriptBase.h (Game at +0x40), as the landed CQ_* quest rows.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_EndGameScript.h"
#include "engine/CGameScriptInterface.h"

void NScript::CQ_EndGameScript::CheckGuildEntering()
{
    while (!QuestStartScreened) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    while (!Game->IsRegionLoaded("HeroGuildComplexInside")) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->SetThingAsUsable(Game->GetThingWithScriptName("MainGuildMap"), false);
    Game->SetHeroGuideToShowQuestCardsWhenSpokenTo(false);
}
