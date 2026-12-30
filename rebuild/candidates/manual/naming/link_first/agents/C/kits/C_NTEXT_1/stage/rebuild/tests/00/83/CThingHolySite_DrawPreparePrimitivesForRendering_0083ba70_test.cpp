// Behaviour test for 0x0083BA70: CThingHolySite::DrawPreparePrimitivesForRendering(info) -- the base class first; when it says yes, the graphic appearance (+0x64)
// The answer of the base class is the answer.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" bool __fastcall Function(void* self, void*, const void* info);
#pragma comment(linker, "/alternatename:@Function@12=?DrawPreparePrimitivesForRendering@CThingHolySite@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z")
static unsigned char g_thing[0x80]; static long g_info, g_appearance; static bool g_yes;
extern "C" bool __fastcall Base(void* self, void*, const void* info) { CHECK(self == g_thing && info == &g_info); Log("base"); return g_yes; }
extern "C" void __fastcall Draw(void* self, void*, const void* info) { CHECK(self == &g_appearance && info == &g_info); Log("draw"); }
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CThingPhysical@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z=@Base@12")
#pragma comment(linker, "/alternatename:?Draw@CTCGraphicAppearance@NGraphicAppearance@@QAEXABVCEnginePrimitivePrepareInfo@@@Z=@Draw@12")
int main()
{
    char* const level = Here();
    At<void*>(g_thing, 0x64) = &g_appearance; for (int k = 0; k < 4; ++k) { g_yes = (k & 1) != 0; CHECK((Dirty(), Function(g_thing, 0, &g_info)) == g_yes); EXPECT(g_yes ? "base draw " : "base "); }
    CHECK(Here() == level);
    printf(g_fails ? "0083ba70_TEST FAIL\n" : "0083ba70_TEST PASS\n");
    return g_fails ? 1 : 0;
}
