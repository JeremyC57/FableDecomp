// Behaviour test for 0x00542140: NUISystem::CIconText::SetValue(id) -- the text of the number from the game's text bank, else from that of the front end
// Both banks there or not, a number the bank knows, does not know or has no text for, number 0; the entry held by others or by the call alone.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static int g_fill = 0x5A; static void FillStack() { char area[0x400]; memset(area, g_fill, sizeof area); }                  // what lies below the stack pointer is known at each call
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void LogF(const char* format, ...) { char line[200]; va_list v; va_start(v, format); vsprintf(line, format, v); va_end(v); Log(line); }

extern "C" void __fastcall Function(void* self, void* edx, unsigned long id);
#pragma comment(linker, "/alternatename:@Function@12=?SetValue@CIconText@NUISystem@@UAEXK@Z")
extern "C" { char* g_gamePointer; char* g_frontPointer; long g_empty; }
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_gamePointer")
#pragma comment(linker, "/alternatename:?m_pNewFrontendGameComponent@CNewFrontendGameComponent@@0PAV1@A=_g_frontPointer")
#pragma comment(linker, "/alternatename:?NullString@CWideString@@2V1@A=_g_empty")
static char g_game[0x100], g_front[0x100], g_banks[2]; static void* g_table[160]; static char g_self[0x200]; static long g_entry[2][4]; static void* g_entryTable[4]; static bool g_known, g_text; static int g_others, g_live;
static void __fastcall Wrong(void*) { ++g_fails; printf("wrong slot\n"); }
static void __fastcall Icons(void* self) { CHECK(self == g_self); Log("icons"); }
static void __fastcall Gone(void* entry) { CHECK(entry == g_entry[0] || entry == g_entry[1]); Log("gone"); }
extern "C" const void* __fastcall GetInfo(void* bank, void*, unsigned long id) { CHECK(id == 0x777); LogF("info%d", (char*)bank - g_banks); return g_known ? g_banks : 0; }
extern "C" void* __fastcall GetEntry(void* bank, void*, void** result, unsigned long id, unsigned long flag) { CHECK(id == 0x777 && flag == 1); int k = (char*)bank - g_banks; LogF("entry%d", k); if (!g_text) { *result = 0; return result; } *result = g_entry[k]; ++g_entry[k][1]; return result; }
extern "C" void* __fastcall GetEntryText(void* entry, void*, long* result) { LogF("text%d", ((char*)entry - (char*)g_entry) / sizeof g_entry[0]); *result = 50 + ((char*)entry - (char*)g_entry) / sizeof g_entry[0]; ++g_live; return result; }
extern "C" const void* __fastcall Assign(long* self, void*, const long* other) { CHECK((char*)self == g_self + 0x15C); LogF("set%ld", *other); *self = *other; return self; }
extern "C" void __fastcall FreeText(long* self) { CHECK(*self >= 50); --g_live; Log("free"); }
#pragma comment(linker, "/alternatename:?GetTextInfo@CDataBank@NGameText@@QBEPBVCDataBankTextEntry@2@K@Z=@GetInfo@12")
#pragma comment(linker, "/alternatename:?GetPTextEntry@CDataBank@NGameText@@QBE?AV?$CIVCountedPointer@$$CBVCTextEntry@NGameText@@@@K_N@Z=@GetEntry@20")
#pragma comment(linker, "/alternatename:?GetText@CTextEntry@NGameText@@QBE?AVCWideString@@XZ=@GetEntryText@12")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=@Assign@12")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@FreeText@4")
int main()
{
    for (int i = 0; i < 160; ++i) g_table[i] = (void*)Wrong; g_table[150] = (void*)Icons; for (int j = 0; j < 4; ++j) g_entryTable[j] = (void*)Wrong; g_entryTable[1] = (void*)Gone;
    At<char*>(g_game, 0x14) = g_banks; At<char*>(g_front, 0x60) = g_banks + 1; g_empty = 9;
    for (int k = 0; k < 64; ++k) {
        bool game = k & 1, front = (k & 2) != 0; g_known = (k & 4) != 0; g_text = (k & 8) != 0; g_others = k >> 4 & 1; unsigned long id = k & 32 ? 0x777 : 0; g_gamePointer = game ? g_game : 0; g_frontPointer = front ? g_front : 0;
        memset(g_self, 0x5A, sizeof g_self); At<void*>(g_self, 0) = g_table; memset(g_entry, 0, sizeof g_entry); for (int e = 0; e < 2; ++e) { g_entry[e][0] = (long)g_entryTable; g_entry[e][1] = g_others; }
        (FillStack(), Function)(g_self, 0, id); char want[200]; int b = game ? 0 : 1; const char* gone = g_others ? "" : "gone ";
        if (!id || !(game || front)) strcpy(want, "set9 icons "); else if (!g_known) sprintf(want, "info%d set9 icons ", b); else if (!g_text) sprintf(want, "info%d entry%d set9 icons ", b, b);
        else sprintf(want, "info%d entry%d %sentry%d text%d set%d free %sicons ", b, b, gone, b, b, 50 + b, gone);
        EXPECT(want); CHECK(g_live == 0 && g_entry[0][1] == g_others && g_entry[1][1] == g_others); CHECK(At<long>(g_self, 0x15C) == (id && (game || front) && g_known && g_text ? 50 + b : 9) && At<long>(g_self, 0x158) == 0x5A5A5A5A && At<long>(g_self, 0x160) == 0x5A5A5A5A);
    }
    printf(g_fails ? "00542140_TEST FAIL\n" : "00542140_TEST PASS\n");
    return g_fails ? 1 : 0;
}
