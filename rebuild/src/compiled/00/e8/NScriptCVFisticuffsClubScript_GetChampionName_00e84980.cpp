// CV_FisticuffsClubScript::GetLeaderName() -- the definition name of the current region's punch-club leader (Bowerstone, Knothole Glade chief, Oakvale, Bandit Camp champion), "An error" for an unknown region, returned by value
// Leaf: ?GetLeaderName@CV_FisticuffsClubScript@NScript@@QAE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E84980, length 133 bytes (jump table at 0x00E84A08 inside the row), `ret 4`.
// Name (run fist, T1B10; was the descriptive GetChampionName, descriptive_names.tsv line removed): Ego_r.pdb 0x00EE2FF0 / FableWin.pdb 0x039F41B0
//   ?GetLeaderName@CV_FisticuffsClubScript@NScript@@QAE?AVCCharString@@XZ. In both PDB orders it follows GetFighterName (Ego_r 0x00EE2F10,
//   FableWin 0x039F3FD0) as this body follows GetFighterName 0x00E848E0; it is the class's only other no-argument CCharString member, and
//   both are region switches of the same size. The caller 0x00E83D50 calls both.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, CCharString copy ctor @ 0x0099EC30,
// ~CCharString @ 0x0099EAE0. Literals: "An error" 0x012EB2AC, "CREATURE_BS_PUNCH_CLUB_CHAMPION_01" 0x012EB314,
// "CREATURE_KG_CHIEF" 0x012EB300, "CREATURE_OV_PUNCH_CLUB_CHAMPION_01" 0x012EB2DC,
// "CREATURE_BC_PUNCH_CLUB_CHAMPION_01" 0x012EB2B8. Twin of GetFighterName 0x00E848E0.
// Shape: an unused "An error" local from an inline by-value helper (VC7.1 has no NRVO: build, copy, destroy) heads the body; the cases in source
// order 1, 4, 2, 3 share one result-construction tail.
// Run fist (T1B10): the class is the shared engine/NScript_CV_FisticuffsClubScript.h (namespace NScript as in Ego_r.pdb / FableWin.pdb;
//   RelevantRegion is its REGION_* enum at +0x48) instead of the row-local model. Same bytes.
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
inline CCharString MakeString(const char* text)    // by value without NRVO: build, copy out, destroy
{
    CCharString result(text);
    return result;
}
CCharString NScript::CV_FisticuffsClubScript::GetLeaderName()
{
    CCharString name = MakeString("An error");
    switch (RelevantRegion)
    {
    case REGION_BOWERSTONE:
        return CCharString("CREATURE_BS_PUNCH_CLUB_CHAMPION_01");
    case REGION_KNOTHOLE:
        return CCharString("CREATURE_KG_CHIEF");
    case REGION_OAKVALE:
        return CCharString("CREATURE_OV_PUNCH_CLUB_CHAMPION_01");
    case REGION_BANDITCAMP:
        return CCharString("CREATURE_BC_PUNCH_CLUB_CHAMPION_01");
    }
    return CCharString("An error");
}