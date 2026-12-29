// Behaviour test for 0x00CBF647 SetGlobalScriptDef(): the definition "SCRIPT_DEF" is looked up in the script definition manager, the result goes into the global pointer. Links the row's object.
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
static char g_manager[8]; static void* g_current = g_manager; extern "C" void* __fastcall GetManager() { return g_current; }
#pragma comment(linker, "/alternatename:?Get@CScriptDefinitionManager@@SIAAV1@XZ=@GetManager@0")
extern "C" { void* g_def[3]; } static bool g_known; static char g_found[4]; extern "C" void __fastcall Function();
class CCharString; class CScriptDef; template<class T> class CDefPointer; class CDefinitionManager { public: template<class T> bool GetDef(const CCharString& name, CDefPointer<const T>* out) const; };
template<> bool CDefinitionManager::GetDef<CScriptDef>(const CCharString& text, CDefPointer<const CScriptDef>* result) const
{
    const void* manager = this; Text* const* name = (Text* const*)&text; void** out = (void**)result;
    CHECK(manager == g_current); CHECK(!strcmp(S(name), "SCRIPT_DEF")); CHECK(g_strings == 1); CHECK(out == g_def); Log("find"); if (g_known) *out = g_found; return g_known;
}
#pragma comment(linker, "/alternatename:?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A=_g_def")
#pragma comment(linker, "/alternatename:@Function@0=?SetGlobalScriptDef@@YIXXZ")
int main()
{
    static char other[8]; for (int i = 0; i < 8; ++i) {
        g_known = (i & 1) != 0; g_current = i & 2 ? other : g_manager; g_def[0] = i & 4 ? other : 0; g_def[1] = g_def[2] = 0; void* before = g_def[0];
        Function(); EXPECT("find "); CHECK(g_def[0] == (g_known ? g_found : before) && !g_def[1] && !g_def[2]); CHECK(g_strings == 0);
    }
    printf(g_fails ? "00cbf647_TEST FAIL\n" : "00cbf647_TEST PASS\n");
    return g_fails ? 1 : 0;
}
