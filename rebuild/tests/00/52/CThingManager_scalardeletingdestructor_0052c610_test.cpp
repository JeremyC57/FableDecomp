// Behaviour test for 0x0052C610: CThingManager::`scalar deleting destructor'(unsigned int) -- the destructor, then operator delete when bit 0 is set
// The other bits do not count; the object is returned.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0CClassFactory@@IAE@E@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?AddNewClassType@CClassFactory@@MAEXABVCClassTypeInit@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?InitThingTypes@CThingManager@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnCreateClass@CThingManager@@MAEXAAVCClass@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnDeleteClass@CThingManager@@MAEXAAVCClass@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetCurrentThingManager@CThing@@SIXAAVCThingManager@@@Z=_Unused")
extern "C" void* __fastcall Function(void* self, void*, unsigned int flags);
#pragma comment(linker, "/alternatename:@Function@12=??_GCThingManager@@UAEPAXI@Z")
static long g_object;
void operator delete(void* block) { CHECK(block == &g_object); Log("delete"); }
extern "C" void __fastcall Destroy(void* self) { CHECK(self == &g_object); Log("destroy"); }
#pragma comment(linker, "/alternatename:??1CThingManager@@UAE@XZ=@Destroy@4")
int main()
{
    char* const level = Here();
    static const unsigned int flags[] = { 0, 1, 2, 3, 0xFFFFFFFE, 0xFFFFFFFF }; for (int i = 0; i < 6; ++i) { CHECK((Dirty(), Function(&g_object, 0, flags[i])) == &g_object); EXPECT(flags[i] & 1 ? "destroy delete " : "destroy "); }
    CHECK(Here() == level);
    printf(g_fails ? "0052c610_TEST FAIL\n" : "CLandscapeBackgroundPatch_0052c610_TEST PASS\n");
    return g_fails ? 1 : 0;
}
