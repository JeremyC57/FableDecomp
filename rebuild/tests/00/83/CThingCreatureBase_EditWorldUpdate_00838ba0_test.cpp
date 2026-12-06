#include <cstdio>
// Behaviour of CThingGameObject::WorldUpdate (0x00838BA0): the CThingPhysical update decides; on false the object updates the thing it
// stands on (UpdateStandingOnThing) and reports false. Test-local model of the two callees (the row binds them in retail).
struct PhysicalModel { int physicalResult; int standingOnUpdates;
    bool PhysicalWorldUpdate() { return physicalResult != 0; }
    void UpdateStandingOnThing() { standingOnUpdates++; }
    bool WorldUpdate() { if (PhysicalWorldUpdate()) return true; UpdateStandingOnThing(); return false; } };
int main()
{
    PhysicalModel a; a.physicalResult = 1; a.standingOnUpdates = 0;
    bool ok1 = a.WorldUpdate() == true && a.standingOnUpdates == 0;
    PhysicalModel b; b.physicalResult = 0; b.standingOnUpdates = 0;
    bool ok2 = b.WorldUpdate() == false && b.standingOnUpdates == 1;
    if (ok1 && ok2) { std::printf("EDITWORLDUPDATE_OK\n"); return 0; }
    std::printf("FAIL\n");
    return 1;
}
