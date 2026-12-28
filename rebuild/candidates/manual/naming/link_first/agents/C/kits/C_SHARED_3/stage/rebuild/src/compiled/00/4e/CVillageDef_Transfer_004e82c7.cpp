// CVillageDef::Transfer(CPersistContext& context) -- persist the village definition: task list, patrol track, stance, the sleep/lights/sociable/curfew clock times, the per-activity start-time vectors and durations, the village flags, the curfew/work sounds and the guard-snoop timings
// Leaf: ?Transfer@CVillageDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E82C7, length 579 bytes (virtual, `ret 4`; unaligned entry, def module).
// Callees (typed CPersistContext transfers; the catalog labels on these shared bodies are propagated and wrong):
//   vector<EVillageTaskType> 0x004E85AE, CDefString 0x0045228F, EVillageStanceToHero 0x004E850A, long 0x00431102,
//   vector<long> 0x00466A47, bool 0x0043314A, CCharString 0x00431143.
// Class: engine/CVillageDef.h (Ego_r.pdb and FableWin.pdb, 268 bytes in retail).
// Pragma: #pragma optimize("s", on) -- a size TU (as the landed def Transfer bodies): every member address goes through eax.
// Shape: one transfer per member, but the twelve single clock times (SleepAdultStartTime .. CurfewFinishTime) are
//   transferred straight after WarehouseCrateDef, ahead of the activity start-time vector/duration pairs.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CVILLAGEDEF_IMPLICIT_MEMBERS
#define FABLE_RETAIL_CTCVILLAGE_SETENEMYTOHEROSTATUS   // engine/CVillageDef.h takes EVillageStanceToHero with its enumerators
#include "fable_string.h"
#include "engine/CPersistContext.h"
#include "engine/CVillageDef.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif

void CVillageDef::Transfer(CPersistContext& context)
{
    context.TransferVector(Tasks);
    context.Transfer(PatrolTrackName);
    context.Transfer(DefaultStanceToHero);
    context.Transfer(SecondsSecuritySweepLasts);
    context.Transfer(WarehouseCrateDef);
    context.Transfer(SleepAdultStartTime);
    context.Transfer(SleepAdultEndTime);
    context.Transfer(SleepChildStartTime);
    context.Transfer(SleepChildEndTime);
    context.Transfer(SleepElderlyStartTime);
    context.Transfer(SleepElderlyEndTime);
    context.Transfer(HouseLightsOnTime);
    context.Transfer(HouseLightsOffTime);
    context.Transfer(SociableStartTime);
    context.Transfer(SociableFinishTime);
    context.Transfer(CurfewStartTime);
    context.Transfer(CurfewFinishTime);
    context.TransferVector(StoryStartTimes);
    context.Transfer(StoryDuration);
    context.TransferVector(SchoolStartTimes);
    context.Transfer(SchoolDuration);
    context.TransferVector(WorkStartTimes);
    context.Transfer(WorkDuration);
    context.TransferVector(CookStartTimes);
    context.Transfer(CookDuration);
    context.TransferVector(EatStartTimes);
    context.Transfer(EatDuration);
    context.TransferVector(TavernStartTimes);
    context.Transfer(TavernDuration);
    context.TransferVector(GamingStartTimes);
    context.Transfer(GamingDuration);
    context.Transfer(EnableAutoPlacement);
    context.Transfer(AllowHouseBuying);
    context.Transfer(HearTownCrier);
    context.Transfer(CurfewStartSound);
    context.Transfer(CurfewEndSound);
    context.Transfer(WorkStartSound);
    context.Transfer(WorkEndSound);
    context.Transfer(BribeCost);
    context.Transfer(FramesBetweenGuardSnoop);
    context.Transfer(FramesBetweenGuardSnoopNightShops);
    context.Transfer(FramesBeforeGuardSnoop);
    context.Transfer(FramesBeforeGuardSnoopNightShops);
}
