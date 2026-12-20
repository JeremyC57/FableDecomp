// Behaviour test for NCreatureMode::CModeDragonRearUp::OnActivate() (0x008D69F0): portable model of the row (the CModeStandBase activation,
// then, when the parent thing's CClass type is 1, the parent creature's SuspendAI(true, this)). The row itself needs the engine's
// CModeStandBase / CThing / CThingAICreature bodies, so the model reproduces its control flow with the same member names.
#include <cstdio>
static int g_baseCalls = 0, g_suspendCalls = 0, g_lastArg = -1; static void* g_lastSuspender = 0;
struct CThingModel { long Type; long GetType() const { return Type; } void SuspendAI(bool suspend, void* suspender) { g_suspendCalls++; g_lastArg = suspend; g_lastSuspender = suspender; } };
struct CModeStandBaseModel { CThingModel& ParentThing; CModeStandBaseModel(CThingModel& t) : ParentThing(t) { } void OnActivate() { g_baseCalls++; } };
struct CModeDragonRearUpModel : CModeStandBaseModel {
    CModeDragonRearUpModel(CThingModel& t) : CModeStandBaseModel(t) { }
    void OnActivate() { CModeStandBaseModel::OnActivate(); if (ParentThing.GetType() == 1) ParentThing.SuspendAI(true, this); }
};
int main()
{
    CThingModel creature; creature.Type = 1; CModeDragonRearUpModel m1(creature); m1.OnActivate();
    if (g_baseCalls != 1 || g_suspendCalls != 1 || g_lastArg != 1 || g_lastSuspender != &m1) { std::printf("FAIL creature\n"); return 1; }
    CThingModel other; other.Type = 2; CModeDragonRearUpModel m2(other); m2.OnActivate();
    if (g_baseCalls != 2 || g_suspendCalls != 1) { std::printf("FAIL other\n"); return 1; }
    std::printf("REARUP_OK\n");
    return 0;
}
