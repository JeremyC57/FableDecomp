// Behaviour test for 0x00A0A940: CRenderManagerCore::Init(IDirect3DDevice9*) -- the base, the device, the system font, the flags and counters, the capabilities and the pixel format of the back buffer
// Every byte of the object, and what stands in it at each of the four calls.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self, void*, void* device);
#pragma comment(linker, "/alternatename:@Function@12=?Init@CRenderManagerCore@@QAEXPAUIDirect3DDevice9@@@Z")
static unsigned char g_core[0x3D40], g_before[0x3D40]; static unsigned char g_display[0x100]; static void* g_table[8]; static void** g_device = g_table;
static void __stdcall Wrong() { CHECK(!"wrong slot"); }
static long __stdcall Caps(void* device, void* caps) { CHECK(device == &g_device && caps == g_core + 0x3A58 && g_core[0x3A57] == 1 && g_core[0x3CFD] == 1); *(long*)caps = 0x1234; Log("caps"); return 0; }
extern "C" void __fastcall Base(void* self, void*, void* device) { CHECK(self == g_core && device == &g_device && At<long>(g_core, 0x3CF0) == 0x5A5A5A5A); Log("base"); }
extern "C" bool __fastcall Font(void* self) { CHECK(self == g_core + 0x3A4C && At<void*>(g_core, 0x3CF0) == &g_device); Log("font"); return true; }
extern "C" void* __fastcall Format(const void* self, void*, long* result) { CHECK(self == g_display + 0x2C); *result = 0x77; Log("format"); return result; }
#pragma comment(linker, "/alternatename:?Init@CRenderStateManager@@QAEXPAUIDirect3DDevice9@@@Z=@Base@12")
#pragma comment(linker, "/alternatename:?Initialise@CSystemFont@@QAE_NXZ=@Font@4")
#pragma comment(linker, "/alternatename:?GetPixelFormat@CSurface@@QBE?AVCPixelFormat@@XZ=@Format@12")
int main()
{
    int i; for (i = 0; i < 8; ++i) g_table[i] = (void*)Wrong; g_table[7] = (void*)Caps; memset(g_core, 0x5A, sizeof g_core); At<void*>(g_core, 0x3A3C) = g_display; memcpy(g_before, g_core, sizeof g_core);
    Function(g_core, 0, &g_device); EXPECT("base font caps format ");
    At<void*>(g_before, 0x3CF0) = &g_device; g_before[0x3A57] = 1; g_before[0x3CFD] = 1; At<long>(g_before, 0x3CCC) = 0; At<long>(g_before, 0x3CF4) = 0; At<long>(g_before, 0x3A58) = 0x1234; At<long>(g_before, 0x3CB8) = 0; g_before[0x3A54] = 0; At<long>(g_before, 0x3A48) = 0x77; g_before[0x3CFC] = 0;
    for (i = 0; i < (int)sizeof g_core; ++i) if (g_core[i] != g_before[i]) { printf("byte +%x\n", i); ++g_fails; }
    printf(g_fails ? "00a0a940_TEST FAIL\n" : "00a0a940_TEST PASS\n");
    return g_fails ? 1 : 0;
}
