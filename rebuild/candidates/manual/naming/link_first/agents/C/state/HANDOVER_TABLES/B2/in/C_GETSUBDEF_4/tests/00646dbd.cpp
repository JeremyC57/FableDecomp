// Behaviour test for 0x00646DBD: NPlayerGui::CAutoPickupBar::DrawStatBarOnLeft -- the bar that shows picked-up things one after the other
// Every mode of the bar, running and paused, with no pickup, one and two; a pickup that is shown already and a new one; times that end above, at and below zero; a definition that others still hold and one that only the bar holds.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void* g_baseTable[32]; static void* g_defTable[8]; static void* g_manager[2]; static long g_info[2][2] = { { 0x1234, -1 }, { 0x1235, -1 } };
static char g_base[2][0x40], g_def[2][0x120]; static bool g_has[2]; static int g_strings, g_looked;
struct Text { const char* Chars; unsigned long Length; };
extern "C" void* __fastcall MakeString(Text** self, void*, const char* text, long length) { CHECK(length == -1); Text* t = new Text; t->Chars = text; t->Length = strlen(text); *self = t; ++g_strings; return self; }
extern "C" void __fastcall FreeString(Text** self) { CHECK(*self != 0); delete *self; *self = 0; --g_strings; }
static void* __fastcall GetInfo(void* base, void*, Text** name) { int k = base == g_base[1]; CHECK(base == g_base[k] && !strcmp((*name)->Chars, "CInventoryItemDef")); ++g_looked; return g_has[k] ? g_info[k] : 0; }
extern "C" void** __fastcall GetDefinition(void* manager, void*, void** result, long index) { int k = index - 0x1234; CHECK(manager == g_manager && (k == 0 || k == 1)); *result = g_def[k]; ++At<long>(g_def[k], 4); return result; }
static void __fastcall DeleteDefinition(void* d) { Log(d == g_def[0] ? "def-gone" : d == g_def[1] ? "def2-gone" : "base-gone"); }
static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
static void SetLookup(bool has, long count)            // count: what others hold of the wanted definition; 0 = the row's own handle is the last
{
    int i; for (i = 0; i < 32; ++i) g_baseTable[i] = (void*)Wrong; for (i = 0; i < 8; ++i) g_defTable[i] = (void*)Wrong;
    g_baseTable[1] = g_defTable[1] = (void*)DeleteDefinition; g_baseTable[14] = (void*)GetInfo; memset(g_base, 0, sizeof g_base); memset(g_def, 0, sizeof g_def); g_looked = 0;
    for (i = 0; i < 2; ++i) { At<void*>(g_base[i], 0) = g_baseTable; At<long>(g_base[i], 4) = 3; At<void*>(g_base[i], 0x1C) = g_manager; At<void*>(g_def[i], 0) = g_defTable; At<long>(g_def[i], 4) = count; g_has[i] = has; }
}
#define LOOKED(times, count) CHECK(g_looked == (times) && g_strings == 0 && At<long>(g_def[0], 4) == (count) && At<long>(g_base[0], 4) == 3 && At<long>(g_base[1], 4) == 3)
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetDefinition@16")

extern "C" void __fastcall Function(void* self, void* edx, const float* info, const void* bank, const void* pos, const void* size, const void* colour, int alpha, int flash);
#pragma comment(linker, "/alternatename:@Function@36=?DrawStatBarOnLeft@CAutoPickupBar@NPlayerGui@@UAEXABVCEnginePrimitivePrepareInfo@@ABVCGraphicDataBank@@ABVC2DVector@@2ABVCRGBColour@@E_N@Z")
static char FillStack() { char room[1024]; memset(room, 0x5A, sizeof room); return room[512]; }        // the function starts on a stack full of 0x5A: a start value that is lost shows
struct Node { Node* Next; Node* Prev; long DefIndex; long Count; float Time; };
static Node g_head, g_nodes[2]; static char g_bar[0x7C], g_guiDef[0x600], g_world[0x100]; static int g_popped, g_drawn; static float g_render[29];
extern "C" { char g_gameObject[0x100]; void* g_game = g_gameObject; }
extern "C" void __fastcall PopFront(Node** list) { CHECK((void*)list == g_bar + 0x68 && *list == &g_head && g_head.Next != &g_head); Node* n = g_head.Next; g_head.Next = n->Next; n->Next->Prev = &g_head; ++g_popped; }
extern "C" void* __fastcall PeekDefinitions(void* game) { CHECK(game == g_gameObject); return g_manager; }
extern "C" void** __fastcall GetConstDefinition(void* manager, void*, void** result, long index) { CHECK(manager == g_manager && (index == 0x51 || index == 0x52)); void* d = g_base[index - 0x51]; *result = d; ++At<long>(d, 4); return result; }
extern "C" void __fastcall DrawBase(void* self, void*, const float* info, const void* bank, const void* pos, const void* size, const void* colour, int alpha, int flash)
{ CHECK(self == g_bar && info == g_render && bank == (void*)0x11 && pos == (void*)0x22 && size == (void*)0x33 && colour == (void*)0x44 && (alpha & 0xFF) == 0x55 && (flash & 0xFF) == 1); ++g_drawn; }
#pragma comment(linker, "/alternatename:?pop_front@?$list@VCAutoPickup@CAutoPickupBar@NPlayerGui@@V?$allocator@VCAutoPickup@CAutoPickupBar@NPlayerGui@@@std@@@std@@QAEXXZ=@PopFront@4")
#pragma comment(linker, "/alternatename:?PeekDefinitionManager@CMainGameComponent@@QBEABVCGameDefinitionManager@@XZ=@PeekDefinitions@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@GetConstDefinition@16")
#pragma comment(linker, "/alternatename:?DrawStatBarOnLeft@CStatBar@NPlayerGui@@UAEXABVCEnginePrimitivePrepareInfo@@ABVCGraphicDataBank@@ABVC2DVector@@2ABVCRGBColour@@E_N@Z=@DrawBase@36")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_game")
static void One(long mode, bool paused, int pickups, bool shown, float left, float seconds, long held)
{
    SetLookup(true, held); g_popped = g_drawn = 0; memset(g_bar, 0, sizeof g_bar); g_render[0] = seconds; At<void*>(g_gameObject, 0x24) = g_world; g_world[0xA4] = paused;
    if (held == 0) At<long>(g_base[0], 4) = At<long>(g_base[1], 4) = 0;
    At<long>(g_def[0], 0x25) = 0x7001; At<long>(g_def[1], 0x25) = 0x7002;
    Node* before = &g_head; g_head.Next = g_head.Prev = &g_head;
    for (int i = 0; i < pickups; ++i) { Node* n = &g_nodes[i]; n->DefIndex = 0x51 + i; n->Count = 3 + 4 * i; n->Time = left; n->Prev = before; n->Next = &g_head; before->Next = n; g_head.Prev = n; before = n; }
    At<void*>(g_bar, 4) = g_guiDef; At<float>(g_guiDef, 0x520) = 4.0f; At<float>(g_guiDef, 0x524) = 2.0f; At<float>(g_bar, 0x10) = -1.0f; At<long>(g_bar, 0x28) = mode; At<long>(g_bar, 0x50) = -5;
    At<Node*>(g_bar, 0x68) = &g_head; At<long>(g_bar, 0x6C) = shown ? 0x51 : 0x99; At<float>(g_bar, 0x78) = left;
    FillStack(); Function(g_bar, 0, g_render, (void*)0x11, (void*)0x22, (void*)0x33, (void*)0x44, 0x55, 1);

    long mode2 = mode, current = shown ? 0x51 : 0x99; float time = left, waiting = left; int popped = 0;          // what must have happened
    if (pickups && !paused && mode == 0) {
        if (!shown) { current = 0x51; time = 4.0f; }
        time -= seconds / 4.0f; if (time <= 0.0f) { mode2 = 3; waiting = 2.0f; }
    } else if (pickups && !paused && mode == 1) {
        waiting -= seconds / 2.0f; if (waiting <= 0.0f) { popped = 1; if (pickups == 2) mode2 = 2; }
    }
    int first = pickups - popped > 0 ? popped : -1;                                                                // the pickup that is drawn
    CHECK(At<long>(g_bar, 0x28) == mode2); CHECK(At<long>(g_bar, 0x6C) == current); CHECK(At<float>(g_bar, 0x78) == waiting); CHECK(g_popped == popped); CHECK(g_drawn == 1); CHECK(At<void*>(g_bar, 4) == g_guiDef);
    if (pickups) CHECK(g_nodes[0].Time == time); if (pickups == 2) CHECK(g_nodes[1].Time == left);
    CHECK(At<long>(g_bar, 0x50) == (first < 0 ? -5 : 0x7001 + first)); CHECK(At<float>(g_bar, 0x10) == (first < 0 ? -1.0f : 3.0f + 4 * first));
    CHECK(g_looked == (first >= 0) && g_strings == 0); long base = held ? 3 : 0; CHECK(At<long>(g_base[0], 4) == base && At<long>(g_base[1], 4) == base && At<long>(g_def[0], 4) == held && At<long>(g_def[1], 4) == held);
    EXPECT(held || first < 0 ? "" : first ? "def2-gone base-gone " : "def-gone base-gone ");
}
int main()
{
    static const float left[] = { 0.25f, 0.5f, 3.0f }, seconds[] = { 0.0f, 1.0f, 16.0f };
    for (int mode = 0; mode < 4; ++mode) for (int k = 0; k < 24; ++k) for (int a = 0; a < 3; ++a) for (int b = 0; b < 3; ++b)
        One(mode, k & 1, (k >> 2) % 3, (k & 2) != 0, left[a], seconds[b], k >= 12);
    printf(g_fails ? "00646dbd_TEST FAIL\n" : "00646dbd_TEST PASS\n");
    return g_fails ? 1 : 0;
}
