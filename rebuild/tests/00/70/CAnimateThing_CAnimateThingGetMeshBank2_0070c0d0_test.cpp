// Behaviour test for 0x0070C0D0 CAnimateThing::GetMeshBank: links the row's object. The mesh bank (+0x3C) of the world (+0x24) of the game.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_main")
#pragma comment(linker, "/alternatename:@Row@4=?GetMeshBank@CAnimateThing@@QBEABVCMeshDataBank@@XZ")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" { void* g_main; } extern "C" void* __fastcall Row(const void* self);
int main()
{
    static char games[2][0x40], worlds[2][0x60], banks[2], self[0x40]; int i;
    for (i = 0; i < 2; ++i) { At<void*>(games[i], 0x24) = worlds[i]; At<void*>(worlds[i], 0x3C) = banks + i; }
    for (i = 0; i < 2; ++i) { g_main = games[i]; WANT(Row(self) == banks + i); WANT(Row(0) == banks + i); }
    printf(g_bad ? "0070c0d0_TEST FAIL\n" : "TEST_PASS_GETMESHBANK2\n");
    return g_bad ? 1 : 0;
}
