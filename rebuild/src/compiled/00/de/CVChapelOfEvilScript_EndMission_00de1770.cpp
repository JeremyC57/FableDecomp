// NScript::CQ_RansomVictimScript::WatchForNewRegion() -- quest thread: wait until the victim is rescued, then on every region-loaded message
//   mark EnteredNewRegion and, in Knothole Glade, make the chief's hut a scripted buyable house with automatic locking overridden
// Leaf: ?WatchForNewRegion@CQ_RansomVictimScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DE1770, plain `ret`.
// Callees: CScriptBase::IsActiveThreadTerminating, CCharString() 0x0099E4B0 / (const char*, long) 0x0099EBF0 / ~ 0x0099EAE0, ~CScriptThing;
//   through Game (+0x40) NewScriptFrame, MsgOnRegionLoaded, IsRegionLoaded, GetThingWithScriptName, SetBuyableHouseAsScripted,
//   OverrideAutomaticHouseLocking. Strings: "KnotholeGlade", "ChiefsHut".
// Identity (LF21; was ?EndMission@CV_ChapelOfEvilScript@@QAEXXZ, a made-up name shared with 0x00D27C00): Ego_r.pdb + FableWin.pdb
//   ?WatchForNewRegion@CQ_RansomVictimScript@NScript@@QAEXXZ. The landed CQ_RansomVictimScript::Main 0x00DE0850 spawns this thread (the
//   function address at 0x00DE0D2D) and binds this exact spelling here (curbind, current sha); engine/CQ_RansomVictimScript.h already
//   declares WatchForNewRegion at 0x00DE1770; the flags it reads and writes are retail +0x4B / +0x52, the Ego_r.pdb members RescuedVictim
//   and EnteredNewRegion. Symbol map: the same name (CAND, cdxr).
// Shape: a script wait loop, then the region-message loop. Class model: the shared engine/CQ_RansomVictimScript.h
//   (FABLE_RETAIL_CQ_RANSOMVICTIMSCRIPT_METHODS) over engine/CLevelScriptBase.h.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_RANSOMVICTIMSCRIPT_METHODS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_RansomVictimScript.h"
#include "engine/CGameScriptInterface.h"

void NScript::CQ_RansomVictimScript::WatchForNewRegion()
{
    while (!RescuedVictim) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    CCharString region;
    while (!IsActiveThreadTerminating()) {
        if (Game->MsgOnRegionLoaded(region)) {
            if (IsActiveThreadTerminating())
                return;
            EnteredNewRegion = true;
            if (Game->IsRegionLoaded("KnotholeGlade")) {
                if (IsActiveThreadTerminating())
                    return;
                Game->SetBuyableHouseAsScripted(Game->GetThingWithScriptName("ChiefsHut"), true);
                Game->OverrideAutomaticHouseLocking(Game->GetThingWithScriptName("ChiefsHut"), true);
            }
        }
        Game->NewScriptFrame();
    }
}
