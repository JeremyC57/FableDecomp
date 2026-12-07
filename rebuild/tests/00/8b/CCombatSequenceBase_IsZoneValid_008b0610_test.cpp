// Behaviour test for CCombatSequenceBase::IsZoneValid() const (0x008B0610): the creature's combat manager predicts the defender's zone
// (defender Target, attacker Creature, frames from slot 16); the result is whether it intersects the sequence's zone mask (slot 15).
#include <cstdio>
class CCombatManager;
class CThingCreatureBase { public: CCombatManager* mgr; CCombatManager& GetCombatManager() { return *mgr; } };
static long g_frames = 0; static const CThingCreatureBase* g_def = 0; static const CThingCreatureBase* g_att = 0;
class CCombatManager { public: unsigned long zone;
    unsigned long GetDefenderZone(const CThingCreatureBase& d, const CThingCreatureBase& a, long f) const { g_def = &d; g_att = &a; g_frames = f; return zone; } };
class CCombatSequenceBase {
public:
    virtual unsigned long GetZone() const { return mask; }
    virtual long GetFramesToPredictTargetPosition() const { return 7; }
    bool IsZoneValid() const
    {
        return (GetZone() & Creature->GetCombatManager().GetDefenderZone(*Target, *Creature, GetFramesToPredictTargetPosition())) != 0 ? true : false;
    }
    unsigned long mask; CThingCreatureBase* Creature; CThingCreatureBase* Target;
};
int main()
{
    CCombatManager m; m.zone = 4;
    CThingCreatureBase c, t; c.mgr = &m; t.mgr = 0;
    CCombatSequenceBase s; s.Creature = &c; s.Target = &t; s.mask = 6;
    if (!s.IsZoneValid() || g_def != &t || g_att != &c || g_frames != 7) { std::printf("008b0610_TEST FAIL\n"); return 1; }
    m.zone = 1;
    if (s.IsZoneValid()) { std::printf("008b0610_TEST FAIL\n"); return 1; }
    std::printf("008b0610_TEST PASS\n");
    return 0;
}
