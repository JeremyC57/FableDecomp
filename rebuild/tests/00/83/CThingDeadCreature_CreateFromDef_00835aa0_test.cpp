// Behaviour test for CThingDeadCreature::CreateFromDef (0x00835AA0): the thing's kill lock (+0x91 bit 6) takes the definition's
// start-kill-locked flag (+0x41 bit 2); the neighbouring bits of both bytes are left alone.
#include <cstdio>
class CThingBaseDef { public: bool AvailableInEditor : 1, AlwaysFrameUpdate : 1, StartKillLocked : 1, LevelLess : 1, Rest : 4; };
class CThingDeadCreature { public:
    unsigned char Dead : 1, CreatedByOwnerThingCreation : 1, IncludeInThingScans : 1, Activated : 1, GloballyLoaded : 1, InLimbo : 1,
        KillLocked : 1, CreatedBySerialisation : 1;
    void CreateFromDef(const CThingBaseDef& def) { KillLocked = def.StartKillLocked; }
};
#define CHECK(c) if (!(c)) { std::printf("00835aa0_TEST FAIL\n"); return 1; }
int main()
{
    CThingBaseDef d; d.AvailableInEditor = 1; d.AlwaysFrameUpdate = 1; d.StartKillLocked = 1; d.LevelLess = 0; d.Rest = 0;
    CThingDeadCreature t; t.Dead = 0; t.CreatedByOwnerThingCreation = 1; t.IncludeInThingScans = 0; t.Activated = 1; t.GloballyLoaded = 0;
    t.InLimbo = 1; t.KillLocked = 0; t.CreatedBySerialisation = 1;
    t.CreateFromDef(d);
    CHECK(t.KillLocked == 1 && t.CreatedByOwnerThingCreation == 1 && t.Activated == 1 && t.InLimbo == 1 && t.CreatedBySerialisation == 1 && t.Dead == 0);
    d.StartKillLocked = 0; d.AvailableInEditor = 0; d.Rest = 15;
    t.CreateFromDef(d);
    CHECK(t.KillLocked == 0 && t.CreatedByOwnerThingCreation == 1 && t.InLimbo == 1 && t.CreatedBySerialisation == 1);
    std::printf("00835aa0_TEST PASS\n");
    return 0;
}
