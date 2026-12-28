// Behaviour test for 0x009BE380: CDisplayManager::CalcPresentationIntervalTime(refresh rate, blanks) -- blanks divided by the rate
// Several rates and counts, negative ones too, as a single float.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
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
extern "C" float __fastcall Function(void* manager, void* edx, long rate, long blanks);
#pragma comment(linker, "/alternatename:@Function@16=?CalcPresentationIntervalTime@CDisplayManager@@AAEMJJ@Z")
int main()
{
    static const long rates[] = { 1, 50, 60, 75, 85, 100, 144, -60 };
    for (int i = 0; i < 8; ++i) for (long blanks = -2; blanks < 9; ++blanks) { float time = Function(0, 0, rates[i], blanks), want = (float)((double)blanks / rates[i]); CHECK(time == want); }
    printf(g_fails ? "009be380_TEST FAIL\n" : "009be380_TEST PASS\n");
    return g_fails ? 1 : 0;
}
