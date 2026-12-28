// Behaviour test for 0x009C1050: CDisplayManager::SetClientWindow(window) -- makes the device again for another window
// Sizes below, at and above 32 on each side, with and without a device and a render manager before it, and a device that cannot be made.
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
extern "C" bool __fastcall Function(void* manager, void* edx, void* window);
#pragma comment(linker, "/alternatename:@Function@12=?SetClientWindow@CDisplayManager@@QAE_NPAUHWND__@@@Z")

static char g_manager[0x300], g_want[sizeof g_manager], g_block[0x3EA8], g_window[4], g_device[8]; static bool g_deviceOk, g_memory; static jmp_buf g_back; static long g_parameters[11];
struct Manager { void** Table; }; static Manager g_old;
static void LogAt(const char* what, const void* where) { sprintf(g_log + strlen(g_log), "%s+%x ", what, (unsigned)((const char*)where - g_manager)); }
extern "C" long __fastcall CreateDevice(void* manager, void*, const long* parameters) { LogAt("device", manager); memcpy(g_parameters, parameters, sizeof g_parameters); return g_deviceOk ? 2 : 0; }
extern "C" void __fastcall ResizeWindow(void* manager) { LogAt("resize", manager); }
extern "C" void* __fastcall RenderManager(void* made, void*, void* manager, const void* path, unsigned long flags) { LogAt("render", manager); LogAt("path", path); CHECK(made == g_block && flags == 0x77); return made; }
extern "C" void __fastcall InitRender(void* render, void*, void* device) { Log("init"); CHECK(render == g_block && device == g_device && At<void*>(g_manager, 8) == g_block); }
static void* __fastcall Delete(Manager* old, void*, unsigned int free) { Log("old"); CHECK(old == &g_old && free == 1 && At<void*>(g_manager, 8) == g_block); return old; }

static long g_size[2];
void* operator new(unsigned int size) { Log("new"); CHECK(size == 0x3EA4); return g_block; }
extern "C" void __fastcall Uninitialise(void* surface) { LogAt("surface", surface); }
extern "C" void __fastcall GetSettings(void* manager, void*, void* window, long* size, long* depth) { LogAt("settings", manager); CHECK(window == g_window && size[0] == 0 && size[1] == 0); size[0] = g_size[0]; size[1] = g_size[1]; *depth = 16; }
static unsigned long __stdcall Release(void* device) { Log("release"); CHECK(device == g_device); return 0; }
static void __stdcall Wrong(void*) { CHECK(false); exit(1); }
#pragma comment(linker, "/alternatename:?Uninitialise@CSurface@@QAEXXZ=@Uninitialise@4")
#pragma comment(linker, "/alternatename:?GetCurrentWindowedSettings@CDisplayManager@@AAEXPAUHWND__@@AAVC2DExtentsI@@AAJ@Z=@GetSettings@20")
#pragma comment(linker, "/alternatename:?CreateDevice@CDisplayManager@@AAE?AW4ECreateDeviceSuccess@1@ABUCCreateDeviceParameters@1@@Z=@CreateDevice@12")
#pragma comment(linker, "/alternatename:?ResizeWindowToBackBufferSize@CDisplayManager@@QAEXXZ=@ResizeWindow@4")
#pragma comment(linker, "/alternatename:??0CRenderManager2D@@QAE@AAVCDisplayManager@@ABVCWideString@@K@Z=@RenderManager@20")
#pragma comment(linker, "/alternatename:?Init@CRenderManagerCore@@QAEXPAUIDirect3DDevice9@@@Z=@InitRender@12")
int main()
{
    void* deviceTable[4] = { (void*)Wrong, (void*)Wrong, (void*)Release, (void*)Wrong }; void* oldTable[2] = { (void*)Delete, (void*)Wrong }; g_old.Table = oldTable; static const long sizes[] = { -4, 31, 32, 33, 800 };
    for (int k = 0; k < 8; ++k) for (int w = 0; w < 5; ++w) for (int h = 0; h < 5; ++h) {
        bool device = (k & 1) != 0, render = (k & 2) != 0; g_deviceOk = (k & 4) != 0; g_size[0] = sizes[w]; g_size[1] = sizes[h]; At<void*>(g_device, 0) = deviceTable; memset(g_block, 0, sizeof g_block);
        for (int i = 0; i < (int)sizeof g_manager; ++i) g_manager[i] = (char)(i * 3 + 1); At<void*>(g_manager, 8) = render ? &g_old : 0; At<void*>(g_manager, 0x58) = device ? g_device : 0; At<long>(g_manager, 0x260) = 0x77; memcpy(g_want, g_manager, sizeof g_want); if (g_deviceOk && render) At<void*>(g_want, 8) = g_block;
        if (render && !device) continue;                                    // the new render manager gets the device
        CHECK(Function(g_manager, 0, g_window) == g_deviceOk); char expected[300]; sprintf(expected, "surface+2c surface+3c %ssettings+0 device+0 %s%s", device ? "release " : "", g_deviceOk ? "resize+0 " : "", g_deviceOk && render ? "new render+0 path+258 old init " : ""); EXPECT(expected);
        CHECK(!memcmp(g_want, g_manager, sizeof g_want)); const long* last = (long*)(g_manager + 0x268); const long* p = g_parameters;
        CHECK(p[0] == (long)g_window && p[1] == (sizes[w] < 32 ? 32 : sizes[w]) && p[2] == (sizes[h] < 32 ? 32 : sizes[h]) && p[3] == 16 && p[4] == last[4] && p[5] == last[5] && p[6] == last[6] && (p[7] & 255) == 0 && p[8] == last[8] && p[9] == last[9] && p[10] == last[10]);
    }
    printf(g_fails ? "009c1050_TEST FAIL\n" : "009c1050_TEST PASS\n");
    return g_fails ? 1 : 0;
}
