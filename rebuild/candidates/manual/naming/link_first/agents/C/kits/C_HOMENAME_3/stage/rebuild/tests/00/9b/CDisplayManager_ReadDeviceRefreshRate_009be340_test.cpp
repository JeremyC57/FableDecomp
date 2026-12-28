// Behaviour test for 0x009BE340: CDisplayManager::ReadDeviceRefreshRate() -- the rate of the mode of the first adapter; throws when Direct3D fails
// Several rates, and each kind of failure.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <setjmp.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??4CSurface@@QAEAAV0@ABV0@@Z=_Unused")
#pragma comment(linker, "/alternatename:?CalculateD3DPresentationInterval@CDisplayManager@@AAEIABVCPresentationIntervalDesc@1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GD3DFormats@@3QBVCD3DFormatInfo@@B=_Unused")
#pragma comment(linker, "/alternatename:?GetClosestDepthBufferFormat@CDisplayManager@@ABE?AVCPixelFormat@@ABU_D3DDISPLAYMODE@@J@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetClosestMode@CDisplayManager@@ABE?AU_D3DDISPLAYMODE@@ABVC2DExtentsI@@J_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetDimensions@CSurface@@QBE?AVC2DExtentsI@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPixelFormat@CSurface@@QBE?AVCPixelFormat@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?Initialise@CPixelFormat@@QAEXW4_D3DFORMAT@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?InitialiseFromPreallocatedSurface@CSurface@@QAEXPAUIDirect3DSurface9@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?PostDeviceReset@CDisplayManager@@AAE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?PreDeviceReset@CDisplayManager@@AAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?SetViewport@CDisplayManager@@QAEXABVC2DBoxI@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?SetupDepthAndBackBufferTextures@CDisplayManager@@AAE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?Uninitialise@CSurface@@QAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Uninitialise@CTexture@@QAEXXZ=_Unused")
extern "C" long __fastcall Function(void* manager);
#pragma comment(linker, "/alternatename:@Function@4=?ReadDeviceRefreshRate@CDisplayManager@@AAEJXZ")
static jmp_buf g_back; static void* g_d3d[1]; static long g_result, g_rate;
static long __stdcall GetAdapterDisplayMode(void* d3d, unsigned int adapter, long* mode) { Log("mode"); CHECK(d3d == g_d3d && adapter == 0); mode[0] = 640; mode[1] = 480; mode[2] = g_rate; mode[3] = 22; return g_result; }

extern "C" void __stdcall _CxxThrowException(void*, const _s__ThrowInfo*) { Log("throw"); longjmp(g_back, 1); }
static void __stdcall Wrong(void*) { CHECK(false); exit(1); }

int main()
{
    void* table[20]; int i; for (i = 0; i < 20; ++i) table[i] = (void*)Wrong; table[8] = (void*)GetAdapterDisplayMode; g_d3d[0] = table; char manager[0x80]; memset(manager, 0x5A, sizeof manager); At<void*>(manager, 0x54) = g_d3d;
    static const long results[] = { 0, 1, -1, (long)0x8876086C }, rates[] = { 0, 60, 75, 1000000 };
    for (i = 0; i < 4; ++i) for (int k = 0; k < 4; ++k) { g_result = results[i]; g_rate = rates[k]; long rate = -7; if (!setjmp(g_back)) rate = Function(manager); CHECK(rate == (g_result < 0 ? -7 : g_rate)); EXPECT(g_result < 0 ? "mode throw " : "mode "); }
    printf(g_fails ? "009be340_TEST FAIL\n" : "009be340_TEST PASS\n");
    return g_fails ? 1 : 0;
}
