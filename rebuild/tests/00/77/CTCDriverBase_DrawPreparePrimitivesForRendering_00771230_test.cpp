// Behaviour test for 0x00771230: CTCDriverBase::DrawPreparePrimitivesForRendering(info) -- draws the graphic appearance (+0x64) of its thing (+4), if there is one
// The information goes on as it is.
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
extern "C" void __fastcall Function(void* self, void*, const void* info);
#pragma comment(linker, "/alternatename:@Function@12=?DrawPreparePrimitivesForRendering@CTCDriverBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z")
static unsigned char g_thing[0x80]; static long g_driver[4], g_info, g_appearance;
extern "C" void __fastcall Draw(void* self, void*, const void* info) { CHECK(self == &g_appearance && info == &g_info); Log("draw"); }
#pragma comment(linker, "/alternatename:?Draw@CTCGraphicAppearance@NGraphicAppearance@@QAEXABVCEnginePrimitivePrepareInfo@@@Z=@Draw@12")
int main()
{
    char* const level = Here();
    g_driver[1] = (long)g_thing; for (int i = 0; i < 100000; ++i) { At<void*>(g_thing, 0x64) = i & 1 ? &g_appearance : 0; (Dirty(), Function(g_driver, 0, &g_info)); if (strcmp(g_log, i & 1 ? "draw " : "")) { CHECK(!"wrong calls"); break; } g_log[0] = 0; }
    CHECK(Here() == level);
    printf(g_fails ? "00771230_TEST FAIL\n" : "00771230_TEST PASS\n");
    return g_fails ? 1 : 0;
}
