// Behaviour test for 0x00C36210: CResourceWorld::ApplyFalloff()
// The cube at +0x4c gets the pair at +0x44, once.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?ApplyFalloff@CResourceWorld@@QAEXXZ")
static char g_world[0x168];
extern "C" void __fastcall Apply(void* self, void*, const void* pair) { CHECK(self == g_world + 0x4c && pair == g_world + 0x44); Log("apply"); }
#pragma comment(linker, "/alternatename:?ApplyFalloff@CAmbientCube@@QAEXABUCFloatPair@@@Z=@Apply@12")
int main()
{
    Function(g_world); EXPECT("apply ");
    printf(g_fails ? "00c36210_TEST FAIL\n" : "RB_c36210_OK\n");
    return g_fails ? 1 : 0;
}
