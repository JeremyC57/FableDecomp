// Behaviour test for 0x00CB5D80 CScriptInfoManager::Init(): a new script definition manager is made current, the definition classes are registered and compiled, the scripts registered, and
// the table of scripts sorted when it is marked dirty. Drawn cases: no memory for the manager; a clean or dirty table before the call; registering that leaves it as it is, marks it or fills it. Links the row's object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static char g_log[4096]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { if (++g_fails < 20) printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
// CCharString is a pointer to its text object, 0 for the empty text
struct Text { char* Chars; long Length; char Buffer[64]; }; static int g_strings;
static Text* NewText(const char* text) { ++g_strings; if (!*text) return 0; Text* t = (Text*)malloc(sizeof(Text)); t->Chars = t->Buffer; strcpy(t->Buffer, text); t->Length = strlen(text); return t; }
static const char* S(Text* const* self) { return *self ? (*self)->Chars : ""; }
static Text** g_at[32]; static void* Born(Text** self) { for (int i = 0; i < 32; ++i) if (!g_at[i]) { g_at[i] = self; return self; } exit(1); }   // where the living strings are
extern "C" void* __fastcall MakeString(Text** self, void*, const char* text, long length) { CHECK(length == -1); *self = NewText(text); return Born(self); }
extern "C" void __fastcall FreeString(Text** self) { int i = 0; while (i < 32 && g_at[i] != self) ++i; CHECK(i < 32); if (i == 32) return; g_at[i] = 0; free(*self); *self = (Text*)1; --g_strings; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
static void* g_table[6]; static char g_block[0xE0], g_old[8]; static bool g_memory; static void* g_current; static char g_self[0x24]; static int g_registers; static Text* g_entries[8];
static void LogP(const char* what, void* p) { char t[80]; sprintf(t, "%s-%s", what, p == g_block ? "new" : p == g_old ? "old" : p == 0 ? "none" : "?"); Log(t); }
void* __cdecl operator new(size_t size) { char t[32]; sprintf(t, "new%x", (unsigned)size); Log(t); return g_memory ? g_block : 0; }
extern "C" void* __fastcall MakeManager(void* self) { LogP("make", self); At<void*>(self, 0) = g_table; return self; }
extern "C" void __fastcall SetManager(void* manager) { LogP("set", manager); g_current = manager ? manager : g_old; }
extern "C" void* __fastcall GetManager() { return g_current; }
static void __fastcall Compile(void* manager) { LogP("compile", manager); } static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
extern "C" void __fastcall Progress(Text** text, float value, bool a, bool b) { CHECK(g_strings == 1 && value == -1.0f && !a && !b); Log(S(text)); }
extern "C" void __fastcall Defs(void* self) { CHECK(self == g_self && g_strings == 0); Log("defs"); }
extern "C" void __fastcall Scripts(void* self)
{
    CHECK(self == g_self && g_strings == 0); Log("scripts"); if (g_registers == 1) At<bool>(self, 0x11) = true; if (g_registers == 2) { At<Text**>(self, 4) = g_entries + 1; At<Text**>(self, 8) = g_entries + 6; At<Text**>(self, 0xC) = g_entries + 8; At<bool>(self, 0x11) = true; }
}
class CCharString; class CScriptInfo; template<class K, class V> class CKeyPairCompareLess { }; namespace std { template<class A, class B> struct pair; template<class I, class C> void __fastcall sort(I first, I last, C less); }
typedef std::pair<CCharString, CScriptInfo> Entry; typedef CKeyPairCompareLess<CCharString, CScriptInfo> Less;
template<> void __fastcall std::sort<Entry*, Less>(Entry* first, Entry* last, Less) { char t[40]; sprintf(t, "sort%d-%d", (Text**)first - g_entries, (Text**)last - g_entries); Log(t); }
#pragma comment(linker, "/alternatename:??0CScriptDefinitionManager@@QAE@XZ=@MakeManager@4")
#pragma comment(linker, "/alternatename:?Set@CScriptDefinitionManager@@SIXPAV1@@Z=@SetManager@4")
#pragma comment(linker, "/alternatename:?Get@CScriptDefinitionManager@@SIAAV1@XZ=@GetManager@0")
#pragma comment(linker, "/alternatename:?DisplayProgress@NProgressDisplay@@YIXABVCCharString@@M_N1@Z=@Progress@16")
#pragma comment(linker, "/alternatename:?RegisterDefs@CScriptInfoManager@@IAEXXZ=@Defs@4")
#pragma comment(linker, "/alternatename:?RegisterScripts@CScriptInfoManager@@IAEXXZ=@Scripts@4")
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?Init@CScriptInfoManager@@QAEXXZ")
int main()
{
    for (int k = 0; k < 6; ++k) g_table[k] = (void*)Wrong; g_table[2] = (void*)Compile; At<void*>(g_old, 0) = g_table;
    for (int i = 0; i < 12; ++i) {
        g_memory = (i & 1) != 0; bool dirty = (i & 2) != 0; g_registers = i / 4; memset(g_block, 0, sizeof g_block); memset(g_self, 0x5A, sizeof g_self); At<Text**>(g_self, 4) = g_entries; At<Text**>(g_self, 8) = g_entries + 3; At<Text**>(g_self, 0xC) = g_entries + 4; At<bool>(g_self, 0x11) = dirty;
        char want[400]; sprintf(want, "newd0 %s Registering Script Defs defs compile-%s Registering Scripts scripts ", g_memory ? "make-new set-new" : "set-none", g_memory ? "new" : "old");
        bool sorts = dirty || g_registers; if (sorts) strcat(want, g_registers == 2 ? "sort1-6 " : "sort0-3 ");
        char after[0x24]; memcpy(after, g_self, sizeof after); if (g_registers == 2) { At<Text**>(after, 4) = g_entries + 1; At<Text**>(after, 8) = g_entries + 6; At<Text**>(after, 0xC) = g_entries + 8; } At<bool>(after, 0x11) = false;
        Function(g_self); EXPECT(want); CHECK(g_strings == 0 && !memcmp(after, g_self, sizeof after));
    }
    printf(g_fails ? "00cb5d80_TEST FAIL\n" : "00cb5d80_TEST PASS\n");
    return g_fails ? 1 : 0;
}
