// Behaviour test for 0x009BF160: CDisplayManager::SetRenderTarget(target) -- renders into the surface and the depth buffer of a target, with a viewport of the whole surface
// Every call in its order; the device refuses the surface or the depth buffer; every byte of the manager that must stay.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" bool __fastcall Function(void* self, void* edx, void* target); static char g_target[0x40];
#pragma comment(linker, "/alternatename:@Function@12=?SetRenderTarget@CDisplayManager@@QAE_NAAVCRenderTarget@@@Z")
static char g_manager[0x2D0]; static void* g_device[1]; static int g_failAt; static long g_dims[2]; static void* g_wantTarget; static void* g_wantDepth;
extern "C" void* __fastcall AssignSurface(char* self, void*, const char* other) { char b[60]; sprintf(b, "surface+%x=%s%x", self - g_manager, "target+", other - g_target); Log(b); At<void*>(self, 4) = At<void*>((void*)other, 4); return self; }
extern "C" long* __fastcall GetDimensions(const char* self, void*, long* result) { CHECK(self == g_manager + 0xC); Log("size"); result[0] = g_dims[0]; result[1] = g_dims[1]; return result; }
extern "C" void __fastcall InitPixels(char* self) { CHECK(self == g_manager && At<long>(g_manager, 0x194) == g_dims[0] && At<long>(g_manager, 0x198) == g_dims[1]); Log("pixels"); }
extern "C" void __fastcall SetViewport(char* self, void*, const long* box) { CHECK(self == g_manager && box[0] == 0 && box[1] == 0 && box[2] == g_dims[0] && box[3] == g_dims[1]); Log("viewport"); }
static long __stdcall SetTarget(void* device, unsigned long index, void* surface) { CHECK(device == g_device && index == 0 && surface == g_wantTarget); Log("target"); return g_failAt == 1 ? (long)0x80004005 : g_failAt == 3 ? 1 : 0; }
static long __stdcall SetDepth(void* device, void* surface) { CHECK(device == g_device && surface == g_wantDepth); Log("depth"); return g_failAt == 2 ? -1 : 0; }
static void __stdcall Wrong(void*) { CHECK(false); exit(1); }
#pragma comment(linker, "/alternatename:??4CSurface@@QAEAAV0@ABV0@@Z=@AssignSurface@12")
#pragma comment(linker, "/alternatename:?GetDimensions@CSurface@@QBE?AVC2DExtentsI@@XZ=@GetDimensions@12")
#pragma comment(linker, "/alternatename:?InitVirtualPixels@CDisplayManager@@AAEXXZ=@InitPixels@4")
#pragma comment(linker, "/alternatename:?SetViewport@CDisplayManager@@QAEXABVC2DBoxI@@@Z=@SetViewport@12")
static void Prepare(int failAt, long x, long y) { static void* table[60]; for (int i = 0; i < 60; ++i) table[i] = (void*)Wrong; table[37] = (void*)SetTarget; table[39] = (void*)SetDepth; g_device[0] = table; memset(g_manager, 0x5A, sizeof g_manager); At<void*>(g_manager, 0x58) = g_device; g_failAt = failAt; g_dims[0] = x; g_dims[1] = y; }

int main()
{
    for (int f = 0; f < 4; ++f) for (long x = 1; x < 3000; x += 799) {
        Prepare(f, x, x + 7); memset(g_target, 0x33, sizeof g_target); g_wantTarget = At<void*>(g_target, 8) = (void*)0x1111; g_wantDepth = At<void*>(g_target, 0x18) = (void*)0x2222; char want[sizeof g_manager]; memcpy(want, g_manager, sizeof want); At<long>(want, 0x10) = 0x1111; At<long>(want, 0x20) = 0x2222; At<long>(want, 0x194) = x; At<long>(want, 0x198) = x + 7;
        CHECK(Function(g_manager, 0, g_target) == (f == 0 || f == 3)); EXPECT(f == 1 ? "surface+c=target+4 surface+1c=target+14 size pixels target " : f == 2 ? "surface+c=target+4 surface+1c=target+14 size pixels target depth " : "surface+c=target+4 surface+1c=target+14 size pixels target depth viewport "); CHECK(!memcmp(want, g_manager, sizeof want));
    }
    printf(g_fails ? "009bf160_TEST FAIL\n" : "FABLETLC_DISPLAY_SET_RENDER_TARGET_BEHAVIOR PASS\n");
    return g_fails ? 1 : 0;
}
