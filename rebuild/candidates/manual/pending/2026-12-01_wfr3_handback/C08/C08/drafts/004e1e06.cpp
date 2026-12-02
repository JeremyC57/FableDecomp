// CVillageDef::operator=(const CVillageDef&) -- memberwise def assignment: CDefClassBase part, the village task vector, the routine start-time vectors and durations, sleep/curfew/lighting times, the three flags, the four curfew/work sound names and the guard-snoop timings; returns *this
// Leaf: ??4CVillageDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E1E06, length 537 bytes; size-optimised def TU.
// Callees: CDefClassBase::operator= @ 0x00431F10, vector<EVillageTaskType>::operator= @ 0x004E201F,
//          vector<long>::operator= @ 0x00454886 (x7), CCharString::operator= @ 0x0099EFB0 (x4).
// Identity: reached through the jmp thunk 0x004E1E01 in slot 19 of vtable 0x01241DDC = CVillageDef
// (rtti-vtables.tsv); the manifest labels this row "CThingBuildingDef::operator=_full" by propagation.
// Layout: PDB CVillageDef (Ego_r) uses 16-byte vectors; the retail STLport vectors are 12 bytes, so
// every member after Tasks sits 4 bytes lower per preceding vector (PatrolTrackName +0x34 ..
// GamingDuration +0xb0, the plain times +0xb4..+0xe0, the bools +0xe4..+0xe6, the sound names
// +0xe8..+0xf4, the snoop timings +0xf8..+0x108) -- exactly the offsets the body uses.
// Shape: memberwise assignment in declaration order; dword members copy through eax.
// Names (wfr3 C08): moved off the row-local CVillageDef / CVillageTaskTypeVector / CLongVector / CDefString / CCharString models onto
//   engine/CVillageDef.h (Ego_r / FableWin members at the retail STLport offsets, sizeof 268, operator= declared) and the STLport vector's
//   out-of-line operator= (FABLE_RETAIL_STLP_VECTOR_ASSIGN, declaration only), so the calls bind
//   ??4?$vector@W4EVillageTaskType@@V?$allocator@W4EVillageTaskType@@@std@@@std@@QAEAAV01@ABV01@@Z (was ??4CVillageTaskTypeVector@@QAEAAU0@ABU0@@Z)
//   and ??4?$vector@JV?$allocator@J@std@@@std@@QAEAAV01@ABV01@@Z (was ??4CLongVector@@QAEAAU0@ABU0@@Z).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "engine/CVillageDef.h"
#pragma optimize("s", on)   // the def module is size-optimised

CVillageDef& CVillageDef::operator=(const CVillageDef& other)
{
    CDefClassBase::operator=(other);
    Tasks = other.Tasks;
    PatrolTrackName = other.PatrolTrackName;
    DefaultStanceToHero = other.DefaultStanceToHero;
    SecondsSecuritySweepLasts = other.SecondsSecuritySweepLasts;
    WarehouseCrateDef = other.WarehouseCrateDef;
    StoryStartTimes = other.StoryStartTimes;
    StoryDuration = other.StoryDuration;
    SchoolStartTimes = other.SchoolStartTimes;
    SchoolDuration = other.SchoolDuration;
    WorkStartTimes = other.WorkStartTimes;
    WorkDuration = other.WorkDuration;
    CookStartTimes = other.CookStartTimes;
    CookDuration = other.CookDuration;
    EatStartTimes = other.EatStartTimes;
    EatDuration = other.EatDuration;
    TavernStartTimes = other.TavernStartTimes;
    TavernDuration = other.TavernDuration;
    GamingStartTimes = other.GamingStartTimes;
    GamingDuration = other.GamingDuration;
    SleepAdultStartTime = other.SleepAdultStartTime;
    SleepAdultEndTime = other.SleepAdultEndTime;
    SleepChildStartTime = other.SleepChildStartTime;
    SleepChildEndTime = other.SleepChildEndTime;
    SleepElderlyStartTime = other.SleepElderlyStartTime;
    SleepElderlyEndTime = other.SleepElderlyEndTime;
    HouseLightsOnTime = other.HouseLightsOnTime;
    HouseLightsOffTime = other.HouseLightsOffTime;
    SociableStartTime = other.SociableStartTime;
    SociableFinishTime = other.SociableFinishTime;
    CurfewStartTime = other.CurfewStartTime;
    CurfewFinishTime = other.CurfewFinishTime;
    EnableAutoPlacement = other.EnableAutoPlacement;
    AllowHouseBuying = other.AllowHouseBuying;
    HearTownCrier = other.HearTownCrier;
    CurfewStartSound = other.CurfewStartSound;
    CurfewEndSound = other.CurfewEndSound;
    WorkStartSound = other.WorkStartSound;
    WorkEndSound = other.WorkEndSound;
    BribeCost = other.BribeCost;
    FramesBetweenGuardSnoop = other.FramesBetweenGuardSnoop;
    FramesBetweenGuardSnoopNightShops = other.FramesBetweenGuardSnoopNightShops;
    FramesBeforeGuardSnoop = other.FramesBeforeGuardSnoop;
    FramesBeforeGuardSnoopNightShops = other.FramesBeforeGuardSnoopNightShops;
    return *this;
}