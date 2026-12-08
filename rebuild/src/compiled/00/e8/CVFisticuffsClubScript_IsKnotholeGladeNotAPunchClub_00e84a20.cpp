// CV_FisticuffsClubScript::IsKnotholeGladeNotAPunchClub() -- Knothole Glade has no punch club until the White Balverine quest is complete, and none while Break Siege, Ransom Victim or Hero Souls Thunder is active
// Leaf: ?IsKnotholeGladeNotAPunchClub@CV_FisticuffsClubScript@NScript@@QAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E84A20, 297 bytes (304 with padding), plain `ret`.
// Callees: CCharString(const char*, long) 0x0099EBF0, ~CCharString 0x0099EAE0, CScriptBase::IsActiveThreadTerminating
//   0x00CB7940; through the interface (+0x40) IsQuestCompleted (slot 286, +0x478) and IsQuestActive (slot 284, +0x470).
// Strings: "Q_WhiteBalverineKnotholeGlade" 0x012C51A8, "Q_BreakSiege" 0x012C4FC8, "Q_RansomVictim" 0x012C48AC,
//   "Q_HeroSoulsThunder" 0x012C332C.
// Shape: one named bool over an `||` chain of four implicit-conversion temporaries: VC7.1 keeps their construction
//   flags as the constant-folded mask in ebx (1/3/7/0xF), zero-initialises the flag word, stores the result in a frame
//   byte and destroys the built temporaries last-first after the chain; both arms end in the script terminate macro
//   (`if (IsActiveThreadTerminating()) return true;`).
// Run fist (T1B10): the class is the shared engine/NScript_CV_FisticuffsClubScript.h (namespace NScript as in Ego_r.pdb / FableWin.pdb;
//   RelevantRegion is its REGION_* enum at +0x48) instead of the row-local model. Same bytes.
// Name: Ego_r.pdb 0x00EE3260 / FableWin.pdb 0x039F4390 ?IsKnotholeGladeNotAPunchClub@CV_FisticuffsClubScript@NScript@@QAE_NXZ.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CLevelScriptBase.h"
#include "engine/NScript_CV_FisticuffsClubScript.h"
using NScript::CV_FisticuffsClubScript;
bool NScript::CV_FisticuffsClubScript::IsKnotholeGladeNotAPunchClub()
{
    bool notAPunchClub = !Game->IsQuestCompleted("Q_WhiteBalverineKnotholeGlade") || Game->IsQuestActive("Q_BreakSiege")
        || Game->IsQuestActive("Q_RansomVictim") || Game->IsQuestActive("Q_HeroSoulsThunder");
    if (notAPunchClub) {
        if (IsActiveThreadTerminating())
            return true;
        return true;
    }
    if (IsActiveThreadTerminating())
        return true;
    return false;
}