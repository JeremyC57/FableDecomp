// Behaviour test for 0x00408820: CUserProfileManager::ResetAssignedInputsWASD() -- the inputs of the WASD scheme for the PC, with or without caps lock; in aggressive mode the default schemes
// Both schemes with the game running, only started, or neither; other holders of the definitions or none; lists without room, with some and with enough.
// Runs the function from the row's object with its own copy of the lookup by name, and that copy alone; the lists are compared element by element, and every text, list and definition is given back.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; if (g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { if (++g_fails < 20) printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self);
static const int ELEMENT = 28;                            // one CActionInputControl
extern "C" { void* g_mainGame; void* g_startup[2]; unsigned char g_leftClick; unsigned char g_aggressive; unsigned char g_noCapsLock; }
static char g_self[0x80]; static char g_gameManager[8], g_startManager[8]; static void* g_table[32]; static int g_strings;
struct Text { const char* Chars; };
extern "C" void* __fastcall MakeString(Text* self, void*, const char* text, long length) { CHECK(length == -1); self->Chars = text; ++g_strings; return self; }
extern "C" void __fastcall FreeString(Text* self) { CHECK(self->Chars != 0); self->Chars = 0; --g_strings; }
extern "C" void* __fastcall GameManager() { CHECK(g_mainGame != 0); Log("game"); return g_gameManager; }
extern "C" void* __fastcall StartManager() { CHECK(g_mainGame == 0 && g_startup[0] != 0); Log("start"); return g_startManager; }
// the definitions, one for each name
static const char* const g_names[4] = { "FABLE_PC_CONTROL_SCHEME_GDD_WASD", "FABLE_PC_CONTROL_SCHEME_GDD_WASD_NO_CAPSLOCK", "-", "--" };
static char g_def[4][0x48]; static char g_lists[4][8 * ELEMENT];
static void __fastcall DeleteDefinition(void* d) { int k; for (k = 0; k < 4 && d != g_def[k]; ++k) ; CHECK(k < 4); char b[16]; sprintf(b, "gone%d", k); Log(b); }
static void __fastcall Wrong(void*) { printf("unexpected virtual call\n"); exit(1); }
static bool g_none; extern "C" void** __fastcall FindDefinition(void* manager, void*, void** result, const Text* name)
{
    CHECK(manager == (g_mainGame ? g_gameManager : g_startManager)); int k; for (k = 0; k < 4 && strcmp(name->Chars, g_names[k]); ++k) ; CHECK(k < 4);
    char b[16]; sprintf(b, "find%d", k); Log(b); *result = 0; if (g_none) return result; *result = g_def[k]; ++At<long>(g_def[k], 4); return result;
}
static int Length(int k) { return (k * 3 + 1) % 5; }          // 1, 4, 2, 0
static bool HasList(int offset, int k) { char* first = At<char*>(g_self, offset); return At<char*>(g_self, offset + 4) - first == Length(k) * ELEMENT && !memcmp(first, g_lists[k], Length(k) * ELEMENT) && (first != g_lists[k]); }
static int g_passive, g_other; static bool g_wantLists;
extern "C" void __fastcall Apply(void* self) { CHECK(self == g_self); Log("apply"); if (g_wantLists) CHECK(HasList(0x54, g_passive) && HasList(0x60, g_other)); }
extern "C" void __fastcall Defaults(void* self) { CHECK(self == g_self); Log("defaults"); }
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_mainGame")
#pragma comment(linker, "/alternatename:?PClass@CStartupDefinitionManager@@1V?$CCountedPointer@VCStartupDefinitionManager@@@@A=_g_startup")
#pragma comment(linker, "/alternatename:?GetPDefFromInstantiationName@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@ABVCCharString@@@Z=@FindDefinition@16")
#pragma comment(linker, "/alternatename:?ApplyValues@CUserProfileManager@@IAEXXZ=@Apply@4")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
#pragma comment(linker, "/alternatename:?Get@CStartupDefinitionManager@@SIAAV1@XZ=@StartManager@0")
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@GameManager@0")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:?g_KeyRedefinerFlag@@3EA=_g_noCapsLock")
#pragma comment(linker, "/alternatename:?ResetAssignedInputs@CUserProfileManager@@QAEXXZ=@Defaults@4")
#pragma comment(linker, "/alternatename:?g_bAggressiveModeAvailable@@3EA=_g_aggressive")
#pragma comment(linker, "/alternatename:@Function@4=?ResetAssignedInputsWASD@CUserProfileManager@@QAEXXZ")

static void Reset(int count, int capacity)                    // what others hold of the definitions; how much room the two lists of the manager have
{
    int i, k; for (i = 0; i < 32; ++i) g_table[i] = (void*)Wrong; g_table[1] = (void*)DeleteDefinition; memset(g_def, 0x11, sizeof g_def); memset(g_self, 0, sizeof g_self);
    for (k = 0; k < 4; ++k) { At<void*>(g_def[k], 0) = g_table; At<long>(g_def[k], 4) = count; At<char*>(g_def[k], 0x3C) = g_lists[k]; At<char*>(g_def[k], 0x40) = At<char*>(g_def[k], 0x44) = g_lists[k] + Length(k) * ELEMENT; for (i = 0; i < (int)sizeof g_lists[k]; ++i) g_lists[k][i] = (char)(k * 50 + i); }
    for (i = 0x54; i <= 0x60; i += 12) { char* p = capacity ? (char*)malloc(capacity * ELEMENT) : 0; At<char*>(g_self, i) = p; At<char*>(g_self, i + 4) = p + (capacity / 2) * ELEMENT; At<char*>(g_self, i + 8) = p + capacity * ELEMENT; }
}
static void Done(int count) { for (int k = 0; k < 4; ++k) CHECK(At<long>(g_def[k], 4) == count); CHECK(g_strings == 0); free(At<void*>(g_self, 0x54)); free(At<void*>(g_self, 0x60)); }
class CControlsDef; class CCharString; template<class T> class CDefPointer; class CDefinitionManager { public: template<class T> bool GetDef(const CCharString& name, CDefPointer<const T>* out) const; };
static void Lookup()                                                       // the row's own copy of GetDef<CControlsDef>(name, out), with an empty handle, one of another definition, one of the same
{
    for (int k = 0; k < 12; ++k) {
        int count = k & 1, kind = (k >> 2) % 3; g_none = (k & 2) != 0; g_mainGame = g_table; Reset(count, 0); char* before = kind == 0 ? 0 : kind == 1 ? g_def[1] : g_def[0]; if (before) ++At<long>(before, 4); void* out = before; Text name = { g_names[0] };
        CHECK(((CDefinitionManager*)g_gameManager)->GetDef(*(const CCharString*)&name, (CDefPointer<const CControlsDef>*)&out) == !g_none); CHECK(out == (g_none ? before : g_def[0])); EXPECT(!g_none && kind == 1 && !count ? "find0 gone1 " : "find0 ");
        if (out) --At<long>(out, 4); Done(count);
    }
    g_none = false;
}
int main()
{
    Lookup();
    for (int k = 0; k < 128; ++k) {
        #define F(n) (((k >> (n)) & 1) != 0)
        g_leftClick = F(0); g_aggressive = (unsigned char)(F(1) ? 0x80 : 0); g_noCapsLock = (unsigned char)(F(1) ? 1 : 0); g_mainGame = F(2) ? (void*)g_table : 0; g_startup[0] = F(3) ? (void*)g_table : 0; int count = k >> 4 & 1, capacity = (k >> 5 & 3) * 2;
        Reset(count, capacity); char want[200];
        g_aggressive = (unsigned char)(g_leftClick ? 0x80 : 0); g_wantLists = !g_aggressive && (g_mainGame || g_startup[0]); g_passive = g_other = g_noCapsLock ? 1 : 0;
        if (g_aggressive) strcpy(want, "defaults "); else if (!g_wantLists) strcpy(want, "apply ");
        else sprintf(want, count ? "%s find%d apply " : "%s find%d gone%d apply ", g_mainGame ? "game" : "start", g_passive, g_passive);
        Function(g_self); EXPECT(want); Done(count);
    }
    printf(g_fails ? "00408820_TEST FAIL\n" : "00408820_TEST PASS\n");
    return g_fails ? 1 : 0;
}
