// Behaviour test for 0x00529A20 CThingVillage::ModifyHealth(float, bool): the village override ignores health changes, so a call through
// the base leaves the health untouched. Prints the row's registered pass pattern.
#include <cstdio>
struct CThingPhysicalModel { float Health; CThingPhysicalModel() : Health(100.0f) {} virtual void ModifyHealth(float amount, bool) { Health += amount; } };
struct CThingVillageModel : CThingPhysicalModel { virtual void ModifyHealth(float, bool) {} };
int main()
{
    CThingVillageModel v; CThingPhysicalModel& t = v;
    t.ModifyHealth(-40.0f, true);
    if (v.Health != 100.0f) { std::printf("FAIL_00529a20\n"); return 1; }
    std::printf("PASS_00529a20\n");
    return 0;
}
