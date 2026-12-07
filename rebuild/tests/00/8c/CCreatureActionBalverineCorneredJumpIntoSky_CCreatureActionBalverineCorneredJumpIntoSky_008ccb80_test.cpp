// Behaviour test for 0x008CCB80 (agent BEH43, run uBV): HEAD's standalone model with the header class names renamed to model types (nf425
// test rule); same logic, same registered pass line.
#include <cstdio>
#include <cstring>
class SoundPairModel { public: long FirstSound; long LastSound; SoundPairModel() : FirstSound(0), LastSound(0) { } };
class VectorModel { public: float X, Y, Z; };
class CreatureModel { public: int id; }; class ThingModel { public: int id; };
static CreatureModel* g_owner; static ThingModel* g_target; static long g_code; static long g_s0, g_s1;
class CombatActionModel { public: virtual void v00() {} unsigned char _body[0x114 - 4];
    CombatActionModel(CreatureModel* owner, ThingModel* target, long actionCode, const SoundPairModel& sound) { g_owner = owner; g_target = target; g_code = actionCode; g_s0 = sound.FirstSound; g_s1 = sound.LastSound; std::memset(_body, 0, sizeof(_body)); } };

class JumpIntoSkyModel : public CombatActionModel { public: VectorModel* EndPos; virtual void v00() {} JumpIntoSkyModel(CreatureModel* owner, ThingModel* target, VectorModel* endPos); };
JumpIntoSkyModel::JumpIntoSkyModel(CreatureModel* owner, ThingModel* target, VectorModel* endPos) : CombatActionModel(owner, target, 150, SoundPairModel()), EndPos(endPos) { }
int main()
{
    CreatureModel owner; ThingModel t; VectorModel d = { 1, 2, 3 }; JumpIntoSkyModel a(&owner, &t, &d);
    if (g_owner != &owner || g_target != &t || g_code != 150 || a.EndPos != &d || (char*)&a.EndPos - (char*)&a != 0x114) { std::printf("008ccb80_TEST FAIL\n"); return 1; }
    std::printf("008ccb80_TEST PASS\n");
    return 0;
}