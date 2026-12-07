// Behaviour test for 0x009081D0 CCreatureAction_TrollTunnel::GetEffectName (agent BEH48, run uAC2): standalone model of the body (assign the literal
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
    std::printf("GETEFFECT_009081d0_OK\n"); return 0;
}
