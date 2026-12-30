// Behaviour test for 0x00690480: CInputProcessInGameMenu::ProcessInput(event, processed) -- sticks and keys while the in-game menu is open
// Both sticks at nine places in both directions; pressed and held keys with every state of the menu; the event that opens the inventory; a menu with a save game index takes nothing.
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
extern "C" void __fastcall Function(void* self, void*, const void* event, void* processed);
#pragma comment(linker, "/alternatename:@Function@16=?ProcessInput@CInputProcessInGameMenu@@UAEXABVCInputEvent@@AAVCProcessedInput@@@Z")
extern "C" { unsigned long g_cookie = 0x1234; void* g_component[2]; }
static unsigned char g_self[0x30], g_menu[0xD0], g_hero[0xA0], g_game[0x20]; static void* g_uiTable[2]; static void** g_ui = g_uiTable; static long g_event, g_processed, g_players, g_player, g_type, g_action; static float g_x, g_y; static bool g_pressed, g_held, g_slider, g_quit, g_save, g_load; static void* g_controlled; static unsigned char g_sent[0x28];
static void __stdcall Wrong() { CHECK(!"wrong slot"); }
static void __fastcall SetEvent(void* self, void*, long event) { char text[16]; CHECK(self == &g_ui); sprintf(text, "ui%ld", event); Log(text); }
extern "C" long __fastcall GetType(const void* self) { CHECK(self == &g_event); return g_type; }
extern "C" void* __fastcall Stick(const void* self, void*, float* result) { CHECK(self == &g_event); result[0] = g_x; result[1] = g_y; return result; }
extern "C" void* __fastcall Instance() { return &g_ui; }
extern "C" void __fastcall Done(void* self) { CHECK(self == &g_processed); Log("done"); }
extern "C" bool __fastcall Pressed(const void* self, void*, const void* event) { CHECK(self == g_self && event == &g_event); return g_pressed; }
extern "C" bool __fastcall Held(const void* self, void*, const void* event) { CHECK(self == g_self && event == &g_event); return g_held; }
extern "C" bool __fastcall IsAction(const void* self, void*, long action, const void* event) { CHECK(self == g_self && event == &g_event); return action == g_action; }
#define MENU(name, flag) extern "C" bool __fastcall name(const void* self) { CHECK(self == g_menu); return flag; }
MENU(Slider, g_slider) MENU(Quit, g_quit) MENU(Save, g_save) MENU(Load, g_load)
extern "C" void __fastcall CloseMenu(void* self) { CHECK(self == g_menu); Log("close"); }
extern "C" void* __fastcall MainPlayer(void* self) { CHECK(self == &g_players); return &g_player; }
extern "C" void* __fastcall Controlled(const void* self) { CHECK(self == &g_player); return g_controlled; }
extern "C" void __fastcall AddData(unsigned char* self, void*, long size, const void* data) { CHECK(size == 4 && self[0x25] == 0); memcpy(self + 5, data, 4); self[0x25] = 4; Log("data"); }
extern "C" void __fastcall AddEvent(void* self, void*, const void* event) { CHECK(self == g_game); memcpy(g_sent, event, 0x28); Log("event"); }
extern "C" void __fastcall CheckCookie(unsigned long cookie) { CHECK(cookie == g_cookie); }
#pragma comment(linker, "/alternatename:___security_cookie=_g_cookie")
#pragma comment(linker, "/alternatename:@__security_check_cookie@4=@CheckCookie@4")
#pragma comment(linker, "/alternatename:?GetType@CInputEvent@@QBE?AW4EInputEventType@@XZ=@GetType@4")
#pragma comment(linker, "/alternatename:?GetJoystickPosition@CInputEvent@@QBE?AVC2DVector@@XZ=@Stick@12")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@Instance@0")
#pragma comment(linker, "/alternatename:?SetAsPerformedEvent@CProcessedInput@@QAEXXZ=@Done@4")
#pragma comment(linker, "/alternatename:?IsEventButtonPressed@CInputProcessGameBase@@IBE_NABVCInputEvent@@@Z=@Pressed@12")
#pragma comment(linker, "/alternatename:?IsEventButtonHeld@CInputProcessGameBase@@IBE_NABVCInputEvent@@@Z=@Held@12")
#pragma comment(linker, "/alternatename:?IsEventGameAction@CInputProcessGameBase@@QBE_NW4EGameAction@@ABVCInputEvent@@@Z=@IsAction@16")
#pragma comment(linker, "/alternatename:?IsAnySliderReceivingInput@CTCInGameMenu@@QBE_NXZ=@Slider@4")
#pragma comment(linker, "/alternatename:?IsQuitMenuReceivingInput@CTCInGameMenu@@QBE_NXZ=@Quit@4")
#pragma comment(linker, "/alternatename:?IsSaveMenuReceivingInput@CTCInGameMenu@@QBE_NXZ=@Save@4")
#pragma comment(linker, "/alternatename:?IsLoadMenuReceivingInput@CTCInGameMenu@@QBE_NXZ=@Load@4")
#pragma comment(linker, "/alternatename:?CloseInGameMenuViaGameEvent@CTCInGameMenu@@QAEXXZ=@CloseMenu@4")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_component")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@MainPlayer@4")
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=@Controlled@4")
#pragma comment(linker, "/alternatename:?AddData@CGameEvent@@QAEXJPBX@Z=@AddData@16")
#pragma comment(linker, "/alternatename:?AddGameEvent@CMainGameComponent@@QAEXABVCGameEvent@@@Z=@AddEvent@12")
int main()
{
    char* const level = Here();
    static const float places[] = { -1.0f, -0.61f, -0.6f, -0.59f, 0.0f, 0.59f, 0.6f, 0.61f, 1.0f }; int i, x, y; g_uiTable[0] = (void*)SetEvent; g_uiTable[1] = (void*)Wrong; At<void*>(g_self, 0x28) = g_menu; g_component[0] = g_game; At<void*>(g_game, 0x1C) = &g_players;
    for (int index = -1; index < 2; ++index) { At<long>(g_menu, 0xC8) = index; const bool open = index == -1;
        for (g_type = 17; g_type < 19; ++g_type) for (x = 0; x < 9; ++x) for (y = 0; y < 9; ++y) { char want[80]; want[0] = 0; g_x = places[x]; g_y = places[y]; const bool left = g_type == 17; if (open) { if (y > 6) strcat(want, left ? "ui1 done " : "ui7 done "); else if (y < 2) strcat(want, left ? "ui0 done " : "ui6 done "); if (left && x > 6) strcat(want, "ui21 done "); else if (left && x < 2) strcat(want, "ui20 done "); }
            Dirty(); Function(g_self, 0, &g_event, &g_processed); EXPECT(want); }
        for (g_type = 0; g_type < 20; ++g_type) if (g_type != 17 && g_type != 18) for (g_action = 0; g_action < 45; ++g_action) for (int state = 0; state < 64; ++state) { char want[80]; want[0] = 0; g_pressed = state & 1; g_held = (state & 2) != 0; g_slider = (state & 4) != 0; g_quit = (state & 8) != 0; g_save = (state & 16) != 0; g_load = (state & 32) != 0;
            const int hero = (state + g_type) % 3; g_controlled = hero ? g_hero : 0; memset(g_hero, 0x7A, sizeof g_hero); g_hero[0x91] = (unsigned char)(hero == 2 ? 0x7A : 0x7B); g_hero[0x90] = 3; const char* menu = g_slider ? "s" : g_quit || g_save || g_load ? "n" : "m"; memset(g_sent, 0, sizeof g_sent);
            if (open && (g_pressed || g_held)) { if (g_action == 37) strcpy(want, "ui0 done "); else if (g_action == 38) strcpy(want, "ui1 done "); else if (g_pressed) { if (g_action == 39) strcpy(want, *menu == 's' ? "ui20 done " : *menu == 'm' ? "ui5 done " : "done "); else if (g_action == 40) strcpy(want, *menu == 's' ? "ui21 done " : *menu == 'm' ? "ui4 done " : "done "); else if (g_action == 33) strcpy(want, "ui4 done "); else if (g_action == 34) strcpy(want, "ui5 done "); else if (g_action == 3) strcpy(want, "close done "); else if (g_action == 2) strcpy(want, hero == 2 ? "close data event done " : "close done "); } }
            Dirty(); Function(g_self, 0, &g_event, &g_processed); EXPECT(want); if (strstr(want, "event")) CHECK(At<long>(g_sent, 0) == 26 && g_sent[4] == 3 && At<long>(g_sent, 5) == 4 && g_sent[0x25] == 4 && g_sent[0x26] == 1 && g_sent[0x27] == 0); }
    }
    CHECK(Here() == level);
    printf(g_fails ? "00690480_TEST FAIL\n" : "00690480_TEST PASS\n");
    return g_fails ? 1 : 0;
}
