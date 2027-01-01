//T CTCEnemy::AreThingsAllies: both things are resolved by CalculateEnemyTC (told whether the other one is of type 2), and they are allies when each one's live component calls the other's thing an ally
struct Part { int Base[3]; unsigned char Off; char Rest[3]; }; struct Thing { int Base[4]; unsigned char Type; char Rest[3]; }; static Thing g_thing[2], g_owner[2]; static Part g_part[2]; static int g_found[2], g_moved[2], g_ally[2], g_asked[2], g_calls;
extern "C" void __fastcall Calculate(const Thing* thing, const Part** part, const Thing** owner, bool other) { int k = thing == &g_thing[1]; CHECK((k || thing == &g_thing[0]) && *owner == thing && *part == 0 && other == (g_thing[!k].Type == 2)); ++g_calls; *part = g_found[k] ? &g_part[k] : 0; if (g_moved[k]) *owner = &g_owner[k]; }
//A 0076cfe0 Calculate 16
extern "C" int __fastcall IsAllyOf(const Part* part, void*, const Thing* thing) { int k = part == &g_part[1]; CHECK((k || part == &g_part[0]) && thing == (g_moved[!k] ? &g_owner[!k] : &g_thing[!k])); ++g_asked[k]; return g_ally[k] | 0x5A00; }
//A 0076d460 IsAllyOf 12
extern "C" int __fastcall Function(const Thing* a, const Thing* b);
//OWN 8
int main()
{
    for (int turn = 0; turn < 4096; ++turn) {
        for (int k = 0; k < 2; ++k) { int s = turn >> (6 * k); g_found[k] = (s & 3) != 0; g_part[k].Off = (s & 12) == 12; g_moved[k] = s >> 4 & 1; g_ally[k] = s >> 5 & 1; g_thing[k].Type = (unsigned char)Random(4); g_asked[k] = 0; } g_calls = 0;
        bool live = g_found[0] && g_found[1] && !g_part[0].Off && !g_part[1].Off; int got = Function(&g_thing[0], &g_thing[1]) & 0xFF;
        CHECK(got == (live && g_ally[0] && g_ally[1]) && g_calls == 2 && g_asked[0] == live && g_asked[1] == live);
    }
