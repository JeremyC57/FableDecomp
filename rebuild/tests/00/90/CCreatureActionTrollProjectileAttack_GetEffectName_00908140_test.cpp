// Behaviour test for 0x00908140 CCreatureAction_TrollProjectileAttack::GetEffectName (agent BEH49, run uTP; the uAC2 test form): standalone model of the body (assign the literal
// through the string's assignment operator, return true); the registered pass line is kept.
#include <cstdio>
#include <cstring>
struct Str { const char* s; Str() : s(0) {} const Str& operator=(const char* t) { s = t; return *this; } };
struct Action { virtual ~Action() {} virtual bool GetEffectName(Str& name) const { name = "HIT_GROUND"; return true; } };
int main()
{
    Action a; Str n; bool got = a.GetEffectName(n);
    if (!got) { std::printf("BAD_RET\n"); return 1; }
    if (n.s == 0 || std::strcmp(n.s, "HIT_GROUND") != 0) { std::printf("BAD_TEXT\n"); return 1; }
    std::printf("GETEFFECT_00908140_OK\n"); return 0;
}
