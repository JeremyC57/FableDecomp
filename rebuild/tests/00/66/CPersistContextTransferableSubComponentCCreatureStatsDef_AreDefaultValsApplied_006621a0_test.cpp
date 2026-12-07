// Behaviour test for CThingCreatureBase::IsAbleToStrafe() const (0x006621A0): the definition's AbleToStrafe flag (the second bit of the
// flag byte at +0x148 of the CThingCreatureDef that PDef (+0xE0) points at).
#include <cstdio>
struct CThingCreatureDef { char Pad[0x148]; bool LeaveDeadCreature:1; bool AbleToStrafe:1; bool CreateDummyOnDeath:1; bool ImmuneToAttack:1; };
struct CThingCreatureBase { char Pad[0xE0]; const CThingCreatureDef* PDef;
    bool IsAbleToStrafe() const { return PDef->AbleToStrafe; } };
int main()
{
    CThingCreatureDef def; unsigned char* flags = (unsigned char*)&def + 0x148;
    CThingCreatureBase creature; creature.PDef = &def;
    *flags = 0x02; if (!creature.IsAbleToStrafe()) { std::printf("006621a0_TEST FAIL\n"); return 1; }
    *flags = 0xFD; if (creature.IsAbleToStrafe()) { std::printf("006621a0_TEST FAIL\n"); return 1; }
    *flags = 0; def.AbleToStrafe = true; if (*flags != 0x02 || !creature.IsAbleToStrafe()) { std::printf("006621a0_TEST FAIL\n"); return 1; }
    std::printf("006621a0_TEST PASS\n"); return 0;
}
