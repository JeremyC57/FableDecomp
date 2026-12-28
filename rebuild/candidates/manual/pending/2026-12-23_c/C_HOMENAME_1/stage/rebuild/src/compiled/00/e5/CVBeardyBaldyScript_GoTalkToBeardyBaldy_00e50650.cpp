// NScript::CV_BeardyBaldyScript::GoTalkToBeardyBaldy() -- mark Beardy Baldy on the small map and take the mark off the barber
// Leaf: ?GoTalkToBeardyBaldy@CV_BeardyBaldyScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E50650. Name: FableWin.pdb and Ego_r.pdb.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_ISALIVE
#define FABLE_RETAIL_CV_BEARDYBALDYSCRIPT_MAIN_PASS27
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CV_BeardyBaldyScript.h"
#include "engine/CGameScriptInterface.h"
inline CScriptThing::~CScriptThing() { }
void NScript::CV_BeardyBaldyScript::GoTalkToBeardyBaldy()
{
    CScriptThing beardy = Game->GetThingWithScriptName("BB_BeardyBaldyMan");
    CScriptThing barber = Game->GetNearestWithDefName(Game->GetHero(), "CREATURE_BOWERSTONE_SLUMS_VILLAGER_FEMALE_BARBER");
    if (beardy.IsAlive()) {
        if (IsActiveThreadTerminating())
            return;
        Game->MiniMapAddMarker(beardy, "HUD_ORB_QUEST_VIGNETTE");
    }
    if (barber.IsAlive()) {
        if (IsActiveThreadTerminating())
            return;
        Game->MiniMapRemoveMarker(barber);
    }
}