// Behaviour test for 0x009C0E50: CDisplayManager::Init(init, exclusive mode) -- the settings, Direct3D, the timer, the device, and the render managers
// Every call in its order, every byte of the object, the parameters of the device; with each kind of render manager wanted, sizes about 32, a card without hardware support, and a device that cannot be made.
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
#pragma comment(linker, "/alternatename:??1CRenderManager2D@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??_GCRenderManager@@UAEPAXI@Z=_Unused")
extern "C" void __fastcall Function(void* manager, void* edx, const void* init, bool exclusive);
#pragma comment(linker, "/alternatename:@Function@16=?Init@CDisplayManager@@QAEXABVCDisplayManagerInit@@_N@Z")

static char g_manager[0x300], g_want[sizeof g_manager], g_block[0x3EA8], g_window[4], g_device[8]; static bool g_deviceOk, g_memory; static jmp_buf g_back; static long g_parameters[11];
struct Manager { void** Table; }; static Manager g_old;
static void LogAt(const char* what, const void* where) { sprintf(g_log + strlen(g_log), "%s+%x ", what, (unsigned)((const char*)where - g_manager)); }
extern "C" long __fastcall CreateDevice(void* manager, void*, const long* parameters) { LogAt("device", manager); memcpy(g_parameters, parameters, sizeof g_parameters); return g_deviceOk ? 2 : 0; }
extern "C" void __fastcall ResizeWindow(void* manager) { LogAt("resize", manager); }
extern "C" void* __fastcall RenderManager(void* made, void*, void* manager, const void* path, unsigned long flags) { LogAt("render", manager); LogAt("path", path); CHECK(made == g_block && flags == 0x77); return made; }
extern "C" void __fastcall InitRender(void* render, void*, void* device) { Log("init"); CHECK(render == g_block && device == g_device && At<void*>(g_manager, 8) == g_block); }
static void* __fastcall Delete(Manager* old, void*, unsigned int free) { Log("old"); CHECK(old == &g_old && free == 1 && At<void*>(g_manager, 8) == g_block); return old; }

static char g_timerBlock[0x14], g_timerOld[0x14]; static void* g_d3d[1]; static bool g_hardware; extern "C" { char g_shader[16]; } static const char* g_init;
void* operator new(unsigned int size) { CHECK(size == 0x3EA4 || size == 0x14); Log(size == 0x14 ? "newtimer" : "new"); return size == 0x14 ? (void*)g_timerBlock : g_block; }
void operator delete(void* block) { Log("delete"); CHECK(block == g_timerOld); }
extern "C" void* __stdcall MakeD3D(unsigned int version) { Log("d3d"); CHECK(version == 0x20); return g_d3d; }
extern "C" void* __fastcall Timer(void* timer) { Log("timer"); CHECK(timer == g_timerBlock); return timer; }
extern "C" void __fastcall TimerGone(void* timer) { Log("timergone"); CHECK(timer == g_timerOld && At<void*>(g_manager, 0x294) == g_timerBlock); }
static long __stdcall GetDeviceCaps(void* d3d, unsigned int adapter, long type, char* caps) { Log(type == 1 ? "caps1" : "caps2"); CHECK(d3d == g_d3d && adapter == 0 && caps == g_manager + 0x5C); return type == 1 && !g_hardware ? -1 : 0; }
extern "C" void* __fastcall SetPath(void* path, void*, const void* from) { LogAt("setpath", path); CHECK(from == g_init + 0x38); return path; }
extern "C" void __fastcall InitShader(void* shader, void*, void* render, void* device) { Log("shader"); CHECK(shader == g_shader && render == g_block && device == g_device); }
extern "C" void __fastcall VirtualPixels(void* manager) { LogAt("pixels", manager); }

extern "C" void __stdcall _CxxThrowException(void*, const _s__ThrowInfo*) { Log("throw"); longjmp(g_back, 1); }
static void __stdcall Wrong(void*) { CHECK(false); exit(1); }
#pragma comment(linker, "/alternatename:_Direct3DCreate9@4=_MakeD3D@4")
#pragma comment(linker, "/alternatename:??0CVsyncCallbackTimer@@QAE@XZ=@Timer@4")
#pragma comment(linker, "/alternatename:??1CVsyncCallbackTimer@@QAE@XZ=@TimerGone@4")
#pragma comment(linker, "/alternatename:?CreateDevice@CDisplayManager@@AAE?AW4ECreateDeviceSuccess@1@ABUCCreateDeviceParameters@1@@Z=@CreateDevice@12")
#pragma comment(linker, "/alternatename:?ResizeWindowToBackBufferSize@CDisplayManager@@QAEXXZ=@ResizeWindow@4")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=@SetPath@12")
#pragma comment(linker, "/alternatename:??0CRenderManager2D@@QAE@AAVCDisplayManager@@ABVCWideString@@K@Z=@RenderManager@20")
#pragma comment(linker, "/alternatename:?Init@CRenderManagerCore@@QAEXPAUIDirect3DDevice9@@@Z=@InitRender@12")
#pragma comment(linker, "/alternatename:?SingletonInstance@CShaderRenderManager@@0V1@A=_g_shader")
#pragma comment(linker, "/alternatename:?Initialise@CShaderRenderManager@@QAEXPAVCRenderManager@@PAUIDirect3DDevice9@@@Z=@InitShader@16")
#pragma comment(linker, "/alternatename:?InitVirtualPixels@CDisplayManager@@QAEXXZ=@VirtualPixels@4")
int main()
{
    void* d3dTable[20]; int i; for (i = 0; i < 20; ++i) d3dTable[i] = (void*)Wrong; d3dTable[14] = (void*)GetDeviceCaps; g_d3d[0] = d3dTable; void* oldTable[2] = { (void*)Delete, (void*)Wrong }; g_old.Table = oldTable; static const long sizes[] = { -4, 31, 32, 33, 800 };
    for (int k = 0; k < 128; ++k) for (int w = 0; w < 5; ++w) {
        bool render = (k & 1) != 0, shader = (k & 2) != 0, exclusive = (k & 4) != 0, before = (k & 16) != 0, timer = (k & 32) != 0; g_deviceOk = (k & 8) != 0; g_hardware = (k & 64) != 0; int h = (w + k) % 5;
        char init[0x3C]; for (i = 0; i < (int)sizeof init; ++i) init[i] = (char)(i * 5 + 3); At<long>(init, 0) = sizes[w]; At<long>(init, 4) = sizes[h]; init[0x10] = render; init[0x11] = shader; At<void*>(init, 0x14) = g_window; init[0x18] = (char)200; init[0x19] = 2; init[0x28] = (char)(k & 1); init[0x29] = (char)(w & 1); At<long>(init, 0x34) = 0x77; g_init = init;
        for (i = 0; i < (int)sizeof g_manager; ++i) g_manager[i] = (char)(i * 3 + 1); At<void*>(g_manager, 8) = before ? &g_old : 0; At<void*>(g_manager, 0x58) = g_device; At<void*>(g_manager, 0x294) = timer ? g_timerOld : 0; memcpy(g_want, g_manager, sizeof g_want);
        g_want[0x255] = 0; g_want[0x1A0] = exclusive; g_want[0x1B0] = render; g_want[0x1B1] = shader && render; At<long>(g_want, 0x1A4) = 0; g_want[0x214] = 0; At<void*>(g_want, 0x1B4) = g_window; At<void*>(g_want, 0x54) = g_d3d; At<void*>(g_want, 0x294) = g_timerBlock; if (g_deviceOk) { At<long>(g_want, 0x260) = 0x77; if (render) At<void*>(g_want, 8) = g_block; }
        bool threw = true; if (!setjmp(g_back)) { Function(g_manager, 0, init, exclusive); threw = false; } CHECK(threw == !g_deviceOk);
        char expected[400]; sprintf(expected, "d3d newtimer timer %scaps1 %sdevice+0 ", timer ? "timergone delete " : "", g_hardware ? "" : "caps2 ");
        if (!g_deviceOk) strcat(expected, "throw "); else { strcat(expected, "resize+0 "); if (render) { sprintf(expected + strlen(expected), "setpath+258 new render+0 path+258 %sinit %s", before ? "old " : "", shader ? "shader " : ""); } strcat(expected, "pixels+0 "); } EXPECT(expected);
        for (i = 0; i < (int)sizeof g_manager; ++i) if (g_manager[i] != g_want[i]) { ++g_fails; printf("case %d: offset %x is %02x, expected %02x\n", k, i, (unsigned char)g_manager[i], (unsigned char)g_want[i]); }
        const long* p = g_parameters; CHECK(p[0] == (long)g_window && p[1] == (sizes[w] < 32 ? 32 : sizes[w]) && p[2] == (sizes[h] < 32 ? 32 : sizes[h]) && p[3] == At<long>(init, 8) && p[4] == 200 && p[5] == 2 && p[6] == At<long>(init, 0xC) && (p[7] & 255) == exclusive && (p[8] & 0xFFFF) == ((k & 1) | (w & 1) << 8) && p[9] == At<long>(init, 0x2C) && p[10] == At<long>(init, 0x1C));
    }
    printf(g_fails ? "009c0e50_TEST FAIL\n" : "009c0e50_TEST PASS\n");
    return g_fails ? 1 : 0;
}
