#include <cstdio>
#include <cstring>
// Behaviour test for 0x00662020: CThingCreatureBase::GetStunnedParticleIndex() const reads the creature def's StunnedParticle (CThingCreatureDef +0xFC; Ego_r +0x104) through the def pointer at +0xE0.
class CThingCreatureBase { public: long GetStunnedParticleIndex() const; };   // the landed row, linked from its object
int main()
{
    static char creature[0x100], def[0x100]; void* pdef = def;
    std::memcpy(creature + 0xE0, &pdef, sizeof(pdef));
    const CThingCreatureBase* c = reinterpret_cast<const CThingCreatureBase*>(creature);
    long v = (long)0x89ABCDEF; std::memcpy(def + 0xFC, &v, sizeof(v));
    if (c->GetStunnedParticleIndex() != v) return 1;
    v = 0; std::memcpy(def + 0xFC, &v, sizeof(v));
    if (c->GetStunnedParticleIndex() != 0) return 2;
    std::printf("GETTER_FIELD_E0_FC_TEST PASS\n"); return 0;
}
