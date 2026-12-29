// Behaviour test for 0x00C37410: the deleting destructor of CGridFractionVisitor
// Flags 0 to 3: the class table of the base always, the block only with bit 0; the call returns the object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??_GCResourceWorldVisitor@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?Visit@CGridFractionVisitor@@UAEXPAUCResourceWorld@@@Z=_Unused")
extern "C" void* __fastcall Function(void* self, void*, unsigned int flags);
#pragma comment(linker, "/alternatename:@Function@12=??_GCGridFractionVisitor@@UAEPAXI@Z")
static long g_object[2];
void __cdecl operator delete(void* block) throw() { CHECK(block == g_object); Log("free"); }
int main()
{
    for (unsigned int flags = 0; flags < 4; ++flags) { g_object[0] = 0x5A5A5A5A; g_object[1] = 0x1234; CHECK(Function(g_object, 0, flags) == g_object && g_object[0] != 0x5A5A5A5A && g_object[1] == 0x1234); EXPECT(flags & 1 ? "free " : ""); }
    printf(g_fails ? "00c37410_TEST FAIL\n" : "CLandscapeBackgroundPatch_00c37410_TEST PASS\n");
    return g_fails ? 1 : 0;
}
