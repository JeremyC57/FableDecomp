// CV_FisticuffsClubScript::GetFighterName() -- the definition name of the current region's punch-club member ("CREATURE_BS/KHG/OV/BC_FISTICUFFS_MEMBER"), "An error" for an unknown region, returned by value
// Leaf: ?GetFighterName@CV_FisticuffsClubScript@NScript@@QAE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E848E0, length 133 bytes (jump table at 0x00E84968 inside the row), `ret 4`.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, CCharString copy ctor @ 0x0099EC30,
// ~CCharString @ 0x0099EAE0. Literals: "An error" 0x012EB2AC, "CREATURE_BS_FISTICUFFS_MEMBER" 0x012EB28C,
// "CREATURE_KHG_FISTICUFFS_MEMBER" 0x012EB26C, "CREATURE_OV_FISTICUFFS_MEMBER" 0x012EB24C,
// "CREATURE_BC_FISTICUFFS_MEMBER" 0x012EB22C.
// Shape: an unused "An error" local from an inline by-value helper (VC7.1 has no NRVO: build, copy, destroy) heads the body; the cases in source
// order 1, 4, 2, 3 share one result-construction tail.
// Run fist (T1B10): the class is the shared engine/NScript_CV_FisticuffsClubScript.h (namespace NScript as in Ego_r.pdb / FableWin.pdb;
//   RelevantRegion is its REGION_* enum at +0x48) instead of the row-local model. Same bytes.
// Name: Ego_r.pdb 0x00EE2F10 / FableWin.pdb 0x039F3FD0 ?GetFighterName@CV_FisticuffsClubScript@NScript@@QAE?AVCCharString@@XZ (the member
//   before GetLeaderName 0x00E84980 in both PDB orders, as in retail).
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
CCharString NScript::CV_FisticuffsClubScript::GetFighterName()
{
    CCharString name = MakeString("An error");
    switch (RelevantRegion)
    {
    case REGION_BOWERSTONE:
        return CCharString("CREATURE_BS_FISTICUFFS_MEMBER");
    case REGION_KNOTHOLE:
        return CCharString("CREATURE_KHG_FISTICUFFS_MEMBER");
    case REGION_OAKVALE:
        return CCharString("CREATURE_OV_FISTICUFFS_MEMBER");
    case REGION_BANDITCAMP:
        return CCharString("CREATURE_BC_FISTICUFFS_MEMBER");
    }
    return CCharString("An error");
}