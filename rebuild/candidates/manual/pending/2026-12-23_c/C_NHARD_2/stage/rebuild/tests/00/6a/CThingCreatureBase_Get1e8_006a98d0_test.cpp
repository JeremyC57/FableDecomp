// Links the row's object: CThingPlayerCreature::GetHeroCombatDef gives the object that the definition pointer of the hero holds.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
extern "C" const void* __fastcall Row(const void* self);
#pragma comment(linker, "/alternatename:@Row@4=?GetHeroCombatDef@CThingPlayerCreature@@QBEABVCHeroCombatDef@@XZ")
int main()
{
    static long self[0x100], def; int i; for (i = 0; i < 0x100; ++i) self[i] = i;
    CHECK(Row(self) == (void*)(0x1E8 / 4)); self[0x1E8 / 4] = (long)&def; CHECK(Row(self) == &def);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("OK_006a98d0\n");
    return 0;
}
