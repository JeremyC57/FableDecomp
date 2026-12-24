#include <cstdio>
// Behaviour test for 0x00662020: CThingCreatureBase::GetStunnedParticleIndex() const reads the creature def's StunnedParticle (CThingCreatureDef +0xFC; Ego_r +0x104) through the def pointer at +0xE0.
struct Def { char pad[0xFC]; long StunnedParticle; };
struct Creature { char pad[0xE0]; Def* PDef; long GetStunnedParticleIndex() const { return PDef->StunnedParticle; } };
int main() {
 Def d; Creature c; c.PDef = &d;
 d.StunnedParticle = (long)0x89ABCDEF; if (c.GetStunnedParticleIndex() != (long)0x89ABCDEF) { std::printf("FAIL\n"); return 1; }
 d.StunnedParticle = 0; if (c.GetStunnedParticleIndex() != 0) { std::printf("FAIL\n"); return 2; }
 std::printf("00662020_TEST PASS\n"); return 0;
}
