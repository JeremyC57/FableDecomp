// Behaviour test for 0x009BFB30: CDisplayManager::ResetDevice(parameters) -- gives back what hangs on the device, resets it for the new mode, and takes its buffers again
// Every call in its order with its arguments, the whole object after it, in a window and on the full screen, with and without multisampling; and each step that can fail.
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
#pragma comment(linker, "/alternatename:?SetViewport@CDisplayManager@@QAEXABVC2DBoxI@@@Z=_Unused")
extern "C" long __fastcall Function(void* manager, void* edx, const void* parameters);
#pragma comment(linker, "/alternatename:@Function@12=?ResetDevice@CDisplayManager@@AAE?AW4ECreateDeviceSuccess@1@ABUCCreateDeviceParameters@1@@Z")
struct Parameters { long First, Width, Height, Depth, ZDepth, BackBuffers, RefreshRate; bool FullScreen; long AtOnce, Blanks, Samples; };
enum { NOTHING, DEVICE_LOST, NO_RESET, NO_MODE, NO_BACK_BUFFER, NO_DEPTH_BUFFER, NO_TEXTURES, NO_POST_RESET, STEPS };
static char g_manager[0x300], g_want[sizeof g_manager]; static Parameters g_parameters; static int g_fail; static bool g_samplesOk; extern "C" { long g_formats[9 * 16]; } static jmp_buf g_back;
static void* g_d3dTable[0x50 / 4]; static void* g_deviceTable[0xB0 / 4]; static void* g_d3d[1]; static void* g_device[1]; static char g_backBuffer[4], g_depthBuffer[4]; static const long g_mode[4] = { 1024, 768, 60, 5 };
static void LogAt(const char* what, const void* where) { sprintf(g_log + strlen(g_log), "%s+%x ", what, (unsigned)((const char*)where - g_manager)); }
extern "C" void __fastcall PreDeviceReset(void* manager) { LogAt("pre", manager); CHECK(!memcmp(g_manager + 0x268, &g_parameters, sizeof g_parameters)); }
extern "C" void __fastcall SurfaceGone(void* surface) { LogAt("surface", surface); }
extern "C" void __fastcall TextureGone(void* texture) { LogAt("texture", texture); }
extern "C" long* __fastcall GetClosestMode(void* manager, void*, long* result, const long* size, long depth, bool fullScreen) { LogAt("mode", manager); CHECK(size[0] == g_parameters.Width && size[1] == g_parameters.Height && depth == g_parameters.Depth && fullScreen == g_parameters.FullScreen); memcpy(result, g_mode, sizeof g_mode); return result; }
extern "C" void __fastcall FormatOf(long* format, void*, long d3dFormat) { Log("format"); CHECK(d3dFormat == g_mode[3]); *format = 7; }
static long __stdcall CheckSamples(void* d3d, unsigned int adapter, long type, long format, long windowed, long samples, void* quality) { Log("samples?"); CHECK(d3d == g_d3d && adapter == 0 && type == 0x31 && format == g_formats[9 * 7] && windowed == 0 && samples == g_parameters.Samples && !quality); return g_samplesOk ? 0 : -1; }
extern "C" long* __fastcall DepthFormat(void* manager, void*, long* result, const long* mode, long depth) { LogAt("depth", manager); CHECK(mode == (long*)(g_manager + 0x1B8) && !memcmp(mode, g_mode, sizeof g_mode) && depth == g_parameters.ZDepth); *result = 11; return result; }
extern "C" unsigned long __fastcall Interval(void* manager, void*, const long* description) { LogAt("interval", manager); CHECK(description == (long*)(g_manager + 0x1CC) && !memcmp(description, &g_parameters.AtOnce, 8)); return 0x123; }
static long __stdcall Reset(void* device, void* present) { Log("reset"); CHECK(device == g_device && present == g_manager + 0x21C && !memcmp(present, g_want + 0x21C, 56)); return g_fail == DEVICE_LOST ? 0x88760868 : g_fail == NO_RESET ? -5 : 0; }
static long __stdcall GetAdapterDisplayMode(void* d3d, unsigned int adapter, long* mode) { Log("adapter"); CHECK(d3d == g_d3d && adapter == 0); if (g_fail == NO_MODE) return -1; mode[0] = 1; mode[1] = 2; mode[2] = 75; mode[3] = 4; return 0; }
static long __stdcall GetBackBuffer(void* device, unsigned int chain, unsigned int buffer, long type, void** surface) { Log("backbuffer"); CHECK(device == g_device && chain == 0 && buffer == 0 && type == 0); *surface = g_backBuffer; return g_fail == NO_BACK_BUFFER ? -1 : 0; }
static long __stdcall GetDepthStencilSurface(void* device, void** surface) { Log("depthbuffer"); CHECK(device == g_device); *surface = g_depthBuffer; return g_fail == NO_DEPTH_BUFFER ? -1 : 0; }
extern "C" void __fastcall Preallocated(void* surface, void*, void* direct, bool flag) { LogAt("take", surface); CHECK(!flag && direct == (surface == g_manager + 0x2C ? g_backBuffer : g_depthBuffer)); }
extern "C" long* __fastcall Dimensions(void* surface, void*, long* result) { LogAt("size", surface); result[0] = 640; result[1] = 480; return result; }
extern "C" long* __fastcall SurfaceFormat(void* surface, void*, long* result) { LogAt("format", surface); *result = surface == g_manager + 0x2C ? 21 : 22; return result; }
extern "C" void* __fastcall Assign(void* surface, void*, const void* from) { LogAt("set", surface); LogAt("from", from); return surface; }
extern "C" bool __fastcall Textures(void* manager) { LogAt("textures", manager); return g_fail != NO_TEXTURES; }
extern "C" bool __fastcall PostDeviceReset(void* manager) { LogAt("post", manager); return g_fail != NO_POST_RESET; }
extern "C" void __stdcall _CxxThrowException(void*, const _s__ThrowInfo*) { Log("throw"); longjmp(g_back, 1); }
static void __stdcall Wrong(void*) { CHECK(false); exit(1); }
#pragma comment(linker, "/alternatename:?PreDeviceReset@CDisplayManager@@AAEXXZ=@PreDeviceReset@4")
#pragma comment(linker, "/alternatename:?Uninitialise@CSurface@@QAEXXZ=@SurfaceGone@4")
#pragma comment(linker, "/alternatename:?Uninitialise@CTexture@@QAEXXZ=@TextureGone@4")
#pragma comment(linker, "/alternatename:?GetClosestMode@CDisplayManager@@ABE?AU_D3DDISPLAYMODE@@ABVC2DExtentsI@@J_N@Z=@GetClosestMode@24")
#pragma comment(linker, "/alternatename:?Initialise@CPixelFormat@@QAEXW4_D3DFORMAT@@@Z=@FormatOf@12")
#pragma comment(linker, "/alternatename:?GD3DFormats@@3QBVCD3DFormatInfo@@B=_g_formats")
#pragma comment(linker, "/alternatename:?GetClosestDepthBufferFormat@CDisplayManager@@ABE?AVCPixelFormat@@ABU_D3DDISPLAYMODE@@J@Z=@DepthFormat@20")
#pragma comment(linker, "/alternatename:?CalculateD3DPresentationInterval@CDisplayManager@@AAEIABVCPresentationIntervalDesc@1@@Z=@Interval@12")
#pragma comment(linker, "/alternatename:?InitialiseFromPreallocatedSurface@CSurface@@QAEXPAUIDirect3DSurface9@@_N@Z=@Preallocated@16")
#pragma comment(linker, "/alternatename:?GetDimensions@CSurface@@QBE?AVC2DExtentsI@@XZ=@Dimensions@12")
#pragma comment(linker, "/alternatename:?GetPixelFormat@CSurface@@QBE?AVCPixelFormat@@XZ=@SurfaceFormat@12")
#pragma comment(linker, "/alternatename:??4CSurface@@QAEAAV0@ABV0@@Z=@Assign@12")
#pragma comment(linker, "/alternatename:?SetupDepthAndBackBufferTextures@CDisplayManager@@AAE_NXZ=@Textures@4")
#pragma comment(linker, "/alternatename:?PostDeviceReset@CDisplayManager@@AAE_NXZ=@PostDeviceReset@4")
int main()
{
    int i; for (i = 0; i < 0x50 / 4; ++i) g_d3dTable[i] = (void*)Wrong; for (i = 0; i < 0xB0 / 4; ++i) g_deviceTable[i] = (void*)Wrong; for (i = 0; i < 9 * 16; ++i) g_formats[i] = 1000 + i;
    g_d3dTable[0x2C / 4] = (void*)CheckSamples; g_d3dTable[0x20 / 4] = (void*)GetAdapterDisplayMode; g_deviceTable[0x40 / 4] = (void*)Reset; g_deviceTable[0x48 / 4] = (void*)GetBackBuffer; g_deviceTable[0xA0 / 4] = (void*)GetDepthStencilSurface; g_d3d[0] = g_d3dTable; g_device[0] = g_deviceTable;
    for (g_fail = 0; g_fail < STEPS; ++g_fail) for (int k = 0; k < 8; ++k) {
        bool full = (k & 1) != 0; g_samplesOk = (k & 4) != 0; memset(&g_parameters, 0x66, sizeof g_parameters); Parameters& p = g_parameters; p.Width = 800; p.Height = 600; p.Depth = 32; p.ZDepth = 24; p.BackBuffers = 2; p.RefreshRate = 85; p.FullScreen = full; p.AtOnce = 0; p.Blanks = 1 + k; p.Samples = k & 2 ? 4 : 0;
        memset(g_manager, 0x5A, sizeof g_manager); At<void*>(g_manager, 0x54) = g_d3d; At<void*>(g_manager, 0x58) = g_device; At<long>(g_manager, 0x5C) = 0x31; memcpy(g_want, g_manager, sizeof g_want);
        long samples = full && g_samplesOk ? p.Samples : 0; memcpy(g_want + 0x268, &p, sizeof p); memcpy(g_want + 0x1B8, g_mode, sizeof g_mode); At<long>(g_want, 0x218) = 0; At<long>(g_want, 0x19C) = 2; memcpy(g_want + 0x1CC, &p.AtOnce, 8); At<long>(g_want, 0x1A4) = samples;
        long present[14] = { 1024, 768, 5, 2, samples, 0, 1, 0x5A5A5A5A, !full, 1, g_formats[9 * 11], 0, full ? 85 : 0, full ? 0x123 : 0 }; memcpy(g_want + 0x21C, present, sizeof present); g_want[0x255] = g_fail == DEVICE_LOST;
        char expected[600]; sprintf(expected, "pre+0 surface+2c surface+3c surface+c surface+1c texture+4c mode+0 %sdepth+0 %sreset ", full && p.Samples ? "format samples? " : "", full ? "interval+0 " : "");
        long result; if (setjmp(g_back)) result = -1; else result = Function(g_manager, 0, &g_parameters);
        if (g_fail != DEVICE_LOST && g_fail != NO_RESET) { strcat(expected, "adapter ");
            if (g_fail == NO_MODE) strcat(expected, "throw ");
            else { strcat(expected, "backbuffer "); At<long>(g_want, 0x1C8) = 75; At<float>(g_want, 0x1D4) = (float)((double)p.Blanks / 75);
                if (g_fail != NO_BACK_BUFFER) { strcat(expected, "take+2c size+2c format+2c depthbuffer "); At<long>(g_want, 0x18C) = 640; At<long>(g_want, 0x190) = 480; At<long>(g_want, 0x1A8) = 21;
                    if (g_fail != NO_DEPTH_BUFFER) { strcat(expected, "take+3c format+3c set+c from+2c set+1c from+3c textures+0 "); At<long>(g_want, 0x1AC) = 22; At<long>(g_want, 0x194) = 640; At<long>(g_want, 0x198) = 480; g_want[0x1A0] = full; if (g_fail != NO_TEXTURES) strcat(expected, "post+0 "); } } } }
        CHECK(result == (g_fail == NO_MODE ? -1 : g_fail == DEVICE_LOST ? 1 : g_fail == NOTHING ? 2 : 0)); EXPECT(expected);
        for (i = 0; i < (int)sizeof g_manager; ++i) if (g_manager[i] != g_want[i]) { ++g_fails; printf("step %d case %d: offset %x is %02x, expected %02x\n", g_fail, k, i, (unsigned char)g_manager[i], (unsigned char)g_want[i]); }
    }
    printf(g_fails ? "009bfb30_TEST FAIL\n" : "009bfb30_TEST PASS\n");
    return g_fails ? 1 : 0;
}
