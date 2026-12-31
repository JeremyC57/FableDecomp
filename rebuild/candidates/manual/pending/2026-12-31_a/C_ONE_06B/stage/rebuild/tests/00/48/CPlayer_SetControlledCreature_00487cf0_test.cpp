// Behaviour test for 0x00487CF0 CPlayer::SetControlledCreature(CThingPlayerCreature*): links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_component")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@ip_dtor@4")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@ip_ctor@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@set_item@12")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@get_item@4")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingPlayerCreature@@@@UAEPAXI@Z=@ip_delete@12")
#pragma comment(linker, "/alternatename:?ResetCamera@CGameCameraManager@@QAEXXZ=@reset_camera@4")
#pragma comment(linker, "/alternatename:?SetView@CDisplayViewManager@@QAEXPAVCViewBase@NDisplayView@@@Z=@set_view@12")
#pragma comment(linker, "/alternatename:??0CView3DThirdPerson@NDisplayView@@QAE@XZ=@view_ctor@4")
#pragma comment(linker, "/alternatename:@row@12=?SetControlledCreature@CPlayer@@QAEXPAVCThingPlayerCreature@@@Z")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
static int g_log[64][3]; static int g_l; static void Log(int what, const void* a, const void* b) { if (g_l < 64) { g_log[g_l][0] = what; g_log[g_l][1] = (int)a; g_log[g_l][2] = (int)b; ++g_l; } }
enum { CTOR = 1, SET, GET, DTOR, NEW, VIEW, SETVIEW, MANAGER, RESET };
static void* g_tmp; static void* g_item; static unsigned char g_player[0x240], g_world[0x40], g_display[0xf0], g_main[0x40], g_block[0x100], g_cameras[8]; static bool g_no_memory; static int g_bad;
extern "C" void* g_component = g_main;
void* operator new(unsigned int size) { Log(NEW, (void*)size, 0); return g_no_memory ? 0 : g_block; }
void operator delete(void*) { ++g_bad; }
extern "C" void* __fastcall ip_ctor(void* t) { g_tmp = t; g_item = (void*)0xBAD; Log(CTOR, 0, 0); return t; }
extern "C" void __fastcall ip_dtor(void* t) { Log(DTOR, 0, 0); if (t != g_tmp) ++g_bad; g_tmp = 0; }
extern "C" void* __fastcall ip_delete(void* t, void*, unsigned) { ++g_bad; return t; }
extern "C" void __fastcall set_item(void* t, void*, void* p) { if (g_tmp && t == g_tmp) { g_item = p; Log(SET, 0, p); } else Log(SET, t, p); }
extern "C" void* __fastcall get_item(void* t) { Log(GET, 0, 0); if (t != g_tmp) ++g_bad; return g_item; }
extern "C" void* __fastcall view_ctor(void* t) { Log(VIEW, t, 0); return t; }
extern "C" void __fastcall set_view(void* t, void*, void* view) { Log(SETVIEW, t, view); }
extern "C" void __fastcall reset_camera(void* t) { Log(RESET, t, 0); }
struct Camera { virtual void v0() { ++g_bad; } virtual void v1() { ++g_bad; } virtual void v2() { ++g_bad; } virtual void v3() { ++g_bad; } virtual void v4() { ++g_bad; } virtual void v5() { ++g_bad; } virtual void v6() { ++g_bad; } virtual void v7() { ++g_bad; } virtual void v8() { ++g_bad; }
    virtual void GetCameraManager(void** out) { Log(MANAGER, this, (void*)g_player[0x216]); *out = g_cameras; } };
static Camera g_camera;
extern "C" void __fastcall row(void* t, void*, void* creature);

int main()
{
    unsigned char was[sizeof g_player]; void* const manager = (void*)0x1230;
    for (g_case = 0; g_case < 8; ++g_case) {
        void* c = g_case & 1 ? 0 : (void*)0x4560; g_no_memory = (g_case & 2) != 0; g_l = g_bad = 0; g_tmp = 0;
        memset(g_player, 0x41, sizeof g_player); if (g_case & 4) g_player[0x216] = 0; *(void**)(g_player + 0x1c) = g_world; *(void**)(g_world + 0x34) = &g_camera; *(void**)(g_main + 0x28) = g_display; *(void**)(g_display + 0xe0) = manager;
        memcpy(was, g_player, sizeof was); was[0x216] = 0;
        row(g_player, 0, c);
        const int item = (int)c, view = g_no_memory ? 0 : (int)g_block; const int one[2] = { (int)(g_player + 0x34), (int)(g_player + 0x2c) }; int want[32][3], w = 0;     // PlayerCharacter first, then ControlledCreature
        #define W(a, b, c) (want[w][0] = a, want[w][1] = (int)(b), want[w][2] = (int)(c), ++w)
        for (int i = 0; i < 2; ++i) { W(CTOR, 0, 0); W(SET, 0, item); W(GET, 0, 0); W(SET, one[i], item); W(DTOR, 0, 0); }
        W(NEW, 0x9c, 0); if (view) W(VIEW, view, 0); W(SETVIEW, manager, view); W(MANAGER, &g_camera, 0); W(RESET, g_cameras, 0);
        CHECK(g_bad == 0 && g_l == w && memcmp(want, g_log, w * sizeof want[0]) == 0 && memcmp(was, g_player, sizeof was) == 0);
    }
    puts("00487cf0_TEST PASS");
    return 0;
}
