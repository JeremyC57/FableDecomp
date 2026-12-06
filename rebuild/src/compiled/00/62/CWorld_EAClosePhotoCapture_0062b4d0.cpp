// CWorld::EAClosePhotoCapture(const CGameEvent* event) -- game-event action: unpause, leave the photojournal-screenshot player mode, close
//   the hero-information screens, and destroy the controlled creature's photojournal-capture screen
// Leaf: ?EAClosePhotoCapture@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0062B4D0, 120 bytes, thiscall `ret 4`: SetAsPaused(false) 0x0049D8F0, GetPlayer 0x0049D850 on the
//   event's player byte (kept in esi), CPlayer::RemoveMode(PLAYER_MODE_TAKE_SCREENSHOT_FOR_PHOTOJOURNAL = 0x2D) 0x00634190,
//   CPlayerGui::GetPHeroInfoScreensManager 0x00437CD0 on the singleton word 0x013B8790 then NHeroInformationScreens::CManager::Close
//   0x0066E73D, GetPControlledCreature 0x00487DC0, the expanded GetTC (TC 0x10E: bit 0x4000 of +0x40, LowerBound 0x0040F020, the key in
//   the dead event slot, the end-or-greater choice), then CTCPhotojournalCapture::DestroyScreen 0x0055D6C0 (landed).
// Identity: Ego_r.pdb + FableWin.pdb ?EAClosePhotoCapture@CWorld@@QAEXPBVCGameEvent@@@Z (engine/CWorld.h _EVENTDISPATCH); the event-action
//   table initialiser 0x0121B9B0 binds it. Same opening as the landed EACloseInGameMenu 0x00629D60.
// Model: engine/CWorld.h (FABLE_RETAIL_CWORLD + _EVENTACTIONS + _EVENTDISPATCH + _SETASPAUSED_DECL_ONLY), engine/CPlayer.h (_REMOVEMODE),
//   engine/CPlayerGui.h, engine/NHeroInformationScreens_CManager.h, engine/CThing.h GetTC (FABLE_RETAIL_CTHING_GETTC_EXPANDED),
//   engine/CTCPhotojournalCapture.h (new add-only _DESTROYSCREEN: the declaration).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCPHOTOJOURNALCAPTURE_DESTROYSCREEN
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_REMOVEMODE
#define FABLE_RETAIL_CGAMEEVENT_DATAPACKAGE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_LAYOUT
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_REGIONLOAD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_EVENTACTIONS
#define FABLE_RETAIL_CWORLD_EVENTDISPATCH
#define FABLE_RETAIL_CWORLD_SETASPAUSED_DECL_ONLY
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCPhotojournalCapture.h"
#include "engine/EPlayerMode.h"
#include "engine/CGameEvent.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerGui.h"
#include "engine/NHeroInformationScreens_CManager.h"
#include "engine/CWorld.h"

void CWorld::EAClosePhotoCapture(const CGameEvent* event)
{
    SetAsPaused(false);
    CPlayer* player = GetPlayer(event->GetPlayerNumber());
    player->RemoveMode(PLAYER_MODE_TAKE_SCREENSHOT_FOR_PHOTOJOURNAL);
    CPlayerGui::Get().GetPHeroInfoScreensManager()->Close();
    CTCPhotojournalCapture* capture;
    if (player->GetPControlledCreature()->GetTC(TCI_PHOTOJOURNAL_CAPTURE, &capture))
        capture->DestroyScreen();
}