#include <cstdio>
// Behaviour test for 0x00662030: CThingCreatureBase::GetStunnedHealthThreshold() const reads the creature def's StunHealthThreshold (CThingCreatureDef +0x78; Ego_r +0x7C) through the def pointer at +0xE0.
struct Def { char pad[0x78]; float StunHealthThreshold; };
struct Creature { char pad[0xE0]; Def* PDef; float GetStunnedHealthThreshold() const { return PDef->StunHealthThreshold; } };
int main() {
 Def d; d.StunHealthThreshold = 2.5f; Creature c; c.PDef = &d;
 if (c.GetStunnedHealthThreshold() != 2.5f) { std::printf("FAIL\n"); return 1; }
 std::printf("00662030_TEST PASS\n"); return 0;
}
