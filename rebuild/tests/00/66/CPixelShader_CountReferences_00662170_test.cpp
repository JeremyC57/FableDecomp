#include <cstdio>
// Behaviour test for 0x00662170: CThingCreatureBase::GetCombatType() const reads the creature def's CombatTypeDef (+0x124) through the
// def pointer at +0xE0.
struct Def { char pad[0x124]; long CombatTypeDef; };
struct Creature { char pad[0xE0]; Def* PDef; long GetCombatType() const { return PDef->CombatTypeDef; } };
int main() {
 Def d; d.CombatTypeDef = 77; Creature c; c.PDef = &d;
 if (c.GetCombatType() != 77) { std::printf("FAIL\n"); return 1; }
 d.CombatTypeDef = 0; if (c.GetCombatType() != 0) { std::printf("FAIL\n"); return 1; }
 std::printf("COUNTREF_OK\n"); return 0;
}
