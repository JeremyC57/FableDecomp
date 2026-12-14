// CTCFishing::FinishFishing(bool caught) -- stops the reel/escape sounds on the hero, closes the fishing mini-game GUI and button prompts, scores a caught fish's weight, posts the finish message and leaves fishing mode
// Name (NF120, PRIORITY q6450): Ego_r.pdb 0x007B2250 / FableWin.pdb 0x026D8E40 ?FinishFishing@CTCFishing@@IAEX_N@Z (protected); the landed
//   FrameUpdate 0x007B0CD0 and CancelButtonPressed 0x007B0CC0 bind it. Was public (QAEX_N); local model respelled in place.
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). By-value members re-padded to the header layout (re-padded by-value maps +8).
// Naming wave 18: the global stand-in g_PlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007B0950, 584 bytes, `ret 4`.
// Callees: CTCBase::PeekPlayerManager @ 0x00686D50, CPlayerManager::GetMainPlayer const @ 0x00449960,
//          CPlayer::GetPControlledCreature @ 0x00487DC0 (Ego_r.pdb names; the const chain), CVectorMap::LowerBound @ 0x0040F020, sound stop @ 0x0066ADD0
//          (manifest "SetToKillOnLevelUnload", folded), CDrawQuestInfo::DisplayMiniGameInfo @ 0x00654593,
//          CCharString(const char*, long) @ 0x0099EBF0, CSubtitleRenderer::SetButton2OverrideText @ 0x0048F881 /
//          SetButton1OverrideText @ 0x0048F7C0, ~CCharString @ 0x0099EAE0, CBaseIntelligentPointer::GetPItem @ 0x00A01B50,
//          CTCHeroOnlineScoreboard::UpdateScoreForActivity @ 0x0055F3B0, CTCBase::GetWorld @ 0x00686A70, message add
//          @ 0x00687540, CThing::GetPlayer @ 0x004C7A30, CPlayer::RemoveMode @ 0x00634190. Globals: player GUI @ 0x013B8790,
//          CMainGameComponent::GetConstantFPS() @ 0x01375550, "" @ 0x0122D70E.
// Layout: Ego_r.pdb CTCFishing (matches retail): PFish +0x0C, Stage +0x14, StageInitialised +0x18, ReelingInSoundID +0x54,
//         FishEscapingSoundID +0x58.
// Shape: the sound ids are read into locals (edi); the empty prompts are implicit const char* conversions (default length
//        -1), so the second temporary lands in the dead `caught` slot; the zero vector and the world are named locals,
//        which builds the vector and calls GetWorld before the message arguments are pushed.
// Name fix (agentNF5 2026-11-10): CPlayer::RemoveMode 0x00634190 takes EPlayerMode (?RemoveMode@CPlayer@@QAEXW4EPlayerMode@@@Z, Ego_r.pdb / FableWin.pdb), was long.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   agentNF16: the global stand-in CMainGameComponent::GetConstantFPS() (0x01375550) is the protected static CMainGameComponent::ConstantFPS
//   (?ConstantFPS@CMainGameComponent@@1JA), read through the inline public accessor GetConstantFPS() (Ego_r + FableWin
//   ?GetConstantFPS@CMainGameComponent@@SIJXZ; shared engine/CMainGameComponent.h). Name-only: the load is the same.
//   Name fix (naming agent NF21, 2026-11-11): 0x00687540 is ?AddMessage@CMessageEventManager@@QAEPAVCMessageEvent@@
//   W4EMessageEventType@@KABVC3DVector@@PAVCThing@@2MMJ@Z (Ego_r.pdb / FableWin.pdb; Ego_r CWorld +0x60 PMessageEventManager),
//   not a CMessageManager member: shared header; the fish goes in the long data dword.
//   CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/007b0950 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?FinishFishing@CTCFishing@@IAEX_N@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_FISHING_STAGES_PASS33
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_PEEKPLAYERMANAGER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCFISHING_PASS22
#define FABLE_RETAIL_CTCFISHING_CANCELBUTTONPRESSED
#define FABLE_RETAIL_CFISHINGDEF_PASS22
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_CTCUNHOLYPOWER_CANCELFORCUTSCENE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_CDRAWQUESTINFO_ELEMENTS
#define FABLE_RETAIL_CDRAWQUESTINFO_ORACLESYMBOLS
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_QUEST_DRAW
#define FABLE_RETAIL_CPLAYERGUI_CTOR
#define FABLE_RETAIL_CSUBTITLERENDERER
#define FABLE_RETAIL_CSUBTITLERENDERER_CUTSCENE
#define FABLE_RETAIL_CSUBTITLERENDERER_BUTTONOVERRIDE
#define FABLE_RETAIL_CSUBTITLERENDERER_SETTEXTINFO
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/CTCFishing.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CTCFish.h"
#include "engine/CMainGameComponent.h"
#include "engine/CPlayerManager.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#include "engine/CPlayerGui.h"
#include "engine/C3DVector.h"
#include "engine/CMessageEventManager.h"
#define FABLE_RETAIL_PLAYER_REMOVEMODE
#include "engine/EPlayerMode.h"
#include "engine/CPlayer.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CWorld.h"
#include "engine/CTCHeroOnlineScoreboard.h"

void CTCFishing::FinishFishing(bool caught)
{
    CThing* hero = PeekPlayerManager().GetMainPlayer().GetPControlledCreature();
    if (!hero || hero->IsDead())
        return;
    CTCSoundPlayer* sound;
    if (ReelingInSoundID && hero->GetTC(&sound)) {
        sound->StopAttachedSound(ReelingInSoundID);
        ReelingInSoundID = 0;
    }
    if (FishEscapingSoundID && hero->GetTC(&sound)) {
        sound->StopAttachedSound(FishEscapingSoundID);
        FishEscapingSoundID = 0;
    }
    CPlayerGui::Get().GetQuestInfo().DisplayMiniGameInfo(false, MINIGAME_FISHING, 0);
    CPlayerGui::Get().GetSubtitleRenderer().SetButton2OverrideText("");
    CPlayerGui::Get().GetSubtitleRenderer().SetCutsceneAsSkippable(false);
    CThing* fish = 0;
    if (caught) {
        fish = PFish.Get();
        CTCHeroOnlineScoreboard* scoreboard;
        hero->GetTC(&scoreboard);
        CTCFish* fishTC = 0;
        PFish.Get()->GetTC(&fishTC);
        scoreboard->UpdateScoreForActivity(CTCHeroOnlineScoreboard::OSA_BIGGEST_FISH, fishTC->GetWeight(), false);
    }
    C3DVector zero(0.0f, 0.0f, 0.0f);
    CWorld* world = &GetWorld();
    world->GetMessageEventManager().AddMessage(MESSAGE_EVENT_FISHING_GAME_FINISHED, CMainGameComponent::GetConstantFPS(), zero, 0, 0, 0.0f, 0.0f, (long)fish);
    if (Stage != STAGE_NONE) {
        Stage = STAGE_NONE;
        StageInitialised = false;
    }
    hero->GetPlayer().RemoveMode(PLAYER_MODE_FISHING);
    CPlayerGui::Get().GetSubtitleRenderer().SetButton1OverrideText("");
}
