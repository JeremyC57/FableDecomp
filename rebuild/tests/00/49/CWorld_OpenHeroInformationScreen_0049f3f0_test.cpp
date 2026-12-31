// Behaviour test for 0x0049F3F0 CWorld::OpenHeroInformationScreen: links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A=_g_gui")
#pragma comment(linker, "/alternatename:?Open@CManager@NHeroInformationScreens@@QAEXXZ=@open_screens@4")
#pragma comment(linker, "/alternatename:?AddMode@CPlayer@@QAEXW4EPlayerMode@@_N@Z=@add_mode@16")
#pragma comment(linker, "/alternatename:?RemoveMode@CPlayer@@QAEXW4EPlayerMode@@@Z=@remove_mode@12")
#pragma comment(linker, "/alternatename:?GetAllRegisteredScreens@CManager@NHeroInformationScreens@@QBEXAAV?$vector@PBVCBase@NHeroInformationScreens@@V?$allocator@PBVCBase@NHeroInformationScreens@@@std@@@std@@@Z=@get_all@12")
#pragma comment(linker, "/alternatename:?GetPHeroInfoScreensManager@CPlayerGui@@QBEPAVCManager@NHeroInformationScreens@@XZ=@get_manager@4")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@get_player@4")
#pragma comment(linker, "/alternatename:@row@12=?OpenHeroInformationScreen@CWorld@@QAEXW4EPlayerMode@@@Z")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
static void* g_freed[64]; static int g_frees;
extern "C" void __cdecl free(void* p) { if (g_frees < 64) g_freed[g_frees] = p; ++g_frees; }   // the program's only free: it records and keeps the block
static int Freed(const void* p) { int n = 0; for (int i = 0; i < g_frees && i < 64; ++i) if (g_freed[i] == p) ++n; return n; }
static char g_players, g_player, g_manager, g_guiobject; static int g_n, g_step, g_bad, g_managers; static void* g_block;
struct Screen { void** vptr; int mode; }; static Screen g_screens[6];
extern "C" { void* g_gui[2] = { &g_guiobject, 0 }; }
static void Step(int want) { if (g_step++ != want) ++g_bad; }
extern "C" void* __fastcall get_player(void* t) { Step(0); if (t != &g_players) ++g_bad; return &g_player; }
extern "C" void* __fastcall get_manager(void* t) { Step(g_managers++ ? 4 + 2 * g_n : 1); if (t != &g_guiobject) ++g_bad; return &g_manager; }
extern "C" void __fastcall get_all(void* t, void*, void** v) { Step(2); if (t != &g_manager || v[0] || v[1] || v[2]) ++g_bad; if (g_n) { Screen** s = (Screen**)malloc(g_n * 4 + 8); for (int i = 0; i < g_n; ++i) s[i] = &g_screens[i]; v[0] = g_block = s; v[1] = s + g_n; v[2] = s + g_n + 2; } }
static int __fastcall Mode(Screen* t) { Step(3 + 2 * (int)(t - g_screens)); return t->mode; }
extern "C" void __fastcall remove_mode(void* t, void*, int mode) { int i = (g_step - 4) / 2; Step(4 + 2 * i); if (t != &g_player || i < 0 || i >= g_n || mode != g_screens[i].mode) ++g_bad; }
extern "C" void __fastcall add_mode(void* t, void*, int mode, int flag) { Step(3 + 2 * g_n); if (t != &g_player || mode != 31 || (flag & 0xff)) ++g_bad; }
extern "C" void __fastcall open_screens(void* t) { Step(5 + 2 * g_n); if (t != &g_manager) ++g_bad; }
extern "C" void __fastcall row(unsigned char* world, void*, int mode);

int main()
{
    void* table[2] = { 0, (void*)Mode };
    for (int n = 0; n <= 6; ++n) for (int paused = 0; paused < 2; ++paused) {
        ++g_case;
        for (int i = 0; i < 6; ++i) { g_screens[i].vptr = table; g_screens[i].mode = 100 + i * 3; }
        unsigned char w[0xB0], was[0xB0]; memset(w, 0x44, sizeof w); *(void**)(w + 0xC) = &g_players; w[0xA4] = (unsigned char)paused; memcpy(was, w, sizeof w); was[0xA4] = 1;
        g_n = n; g_step = g_bad = g_managers = g_frees = 0; g_block = 0;
        row(w, 0, 31);
        CHECK(g_bad == 0 && g_step == 6 + 2 * n && memcmp(w, was, sizeof w) == 0 && g_frees == (n > 0) && (n == 0 || g_freed[0] == g_block));
    }
    puts("0049f3f0_TEST PASS");
    return 0;
}
