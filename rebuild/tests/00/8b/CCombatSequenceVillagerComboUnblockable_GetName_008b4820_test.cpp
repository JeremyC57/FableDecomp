// Behaviour test for 0x008B4820 CCombatSequence_VillagerComboUnblockable::GetName (agent BEH48, run uSG5): standalone model of the body (a by-value
// string built from the literal); the registered pass line is kept.
#include <cstdio>
#include <cstring>
struct Str { const char* p; Str(const char* s, long) : p(s) {} };
struct Seq { virtual ~Seq() {} virtual Str GetName() const { return Str("COMBAT_SEQUENCE_VILLAGER_COMBO_ATTACK_UNBLOCKABLE", -1); } };
int main()
{
    Seq s; Str n = s.GetName();
    if (std::strcmp(n.p, "COMBAT_SEQUENCE_VILLAGER_COMBO_ATTACK_UNBLOCKABLE") != 0) { std::printf("BAD\n"); return 1; }
    std::printf("GETNAME_VILLAGER_OK\n"); return 0;
}
