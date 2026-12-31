// Behaviour test for 0x008942C0 CGameScriptInterface::MsgOnChestOpeningCancelled() const: links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:?RemoveMessage@CMessageEventManager@@QAEXPBVCMessageEvent@@@Z=@remove_message@12")
#pragma comment(linker, "/alternatename:?GetMaxWorldFrameForMessages@CGameScriptInterface@@IBEJXZ=@max_frame@8")
#pragma comment(linker, "/alternatename:?GetMinWorldFrameForMessages@CGameScriptInterface@@IBEJXZ=@min_frame@8")
#pragma comment(linker, "/alternatename:@row@8=?MsgOnChestOpeningCancelled@CGameScriptInterface@@UBE_NXZ")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
static char g_log[32]; static int g_l, g_bad; static void Log(char c) { if (g_l < 31) g_log[g_l++] = c; g_log[g_l] = 0; }
static void* g_self[4]; static void* g_world[0x40]; static int g_manager[4]; class CMessageEvent; static const CMessageEvent* g_found;
extern "C" long __fastcall min_frame(void* t, void*) { Log('m'); if (t != g_self) ++g_bad; return 11; }
extern "C" long __fastcall max_frame(void* t, void*) { Log('M'); if (t != g_self) ++g_bad; return 22; }
extern "C" void __fastcall remove_message(void* t, void*, const CMessageEvent* e) { Log('r'); if (t != g_manager || e != g_found) ++g_bad; }
class CMessageEventFilter_IsOfType { public: long type; };
class CMessageEventManager { public: template<class F> const CMessageEvent* FindMostRecentMessage(const F& filter) const; };
template<> const CMessageEvent* CMessageEventManager::FindMostRecentMessage<CMessageEventFilter_IsOfType>(const CMessageEventFilter_IsOfType& filter) const { Log('f'); if ((const void*)this != g_manager || filter.type != 72) ++g_bad; return g_found; }
extern "C" unsigned char __fastcall row(void* t, void*);

int main()
{
    for (int found = 0; found < 2; ++found) {
        ++g_case; memset(g_world, 0x33, sizeof g_world); g_self[0] = g_self[2] = g_self[3] = (void*)0x44444444; g_self[1] = g_world; g_world[0x60 / 4] = g_manager; g_l = g_bad = 0; g_found = found ? (const CMessageEvent*)0x1234 : 0;
        CHECK(row(g_self, 0) == found); CHECK(strcmp(g_log, found ? "mMfr" : "mMf") == 0 && g_bad == 0);
    }
    puts("CGameScriptInterface_008942c0_TEST PASS");
    return 0;
}
