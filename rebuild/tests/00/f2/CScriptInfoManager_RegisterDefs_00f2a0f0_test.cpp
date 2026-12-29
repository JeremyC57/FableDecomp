// Behaviour test for 0x00F2A0F0 CScriptInfoManager::RegisterDefs(): three classes are added to the script definition manager, each with its name and its Alloc function. Links the row's object.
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
extern "C" void* __fastcall CopyString(Text** self, void*, Text** from) { *self = NewText(S(from)); return Born(self); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyString@12")
static char g_manager[8]; static void* g_current = g_manager; extern "C" void* __fastcall GetManager() { return g_current; }
#pragma comment(linker, "/alternatename:?Get@CScriptDefinitionManager@@SIAAV1@XZ=@GetManager@0")
struct Init { Text* Name; void* (__fastcall *Alloc)(); };
extern "C" void* __fastcall AllocScript() { return (void*)"Script"; } extern "C" void* __fastcall AllocCutscene() { return (void*)"Cutscene"; } extern "C" void* __fastcall AllocRegion() { return (void*)"Region"; }
extern "C" void __fastcall AddClass(void* manager, void*, Init* init) { CHECK(manager == g_current && g_strings == 2); Log(S(&init->Name)); Log((const char*)init->Alloc()); }
#pragma comment(linker, "/alternatename:?AddDefClass@CDefinitionManager@@QAEXABVCDefClassInit@@@Z=@AddClass@12")
#pragma comment(linker, "/alternatename:?Alloc@CScriptDef@@SIPAVCDefClassBase@@XZ=@AllocScript@0")
#pragma comment(linker, "/alternatename:?Alloc@CCutsceneDef@@SIPAVCDefClassBase@@XZ=@AllocCutscene@0")
#pragma comment(linker, "/alternatename:?Alloc@CRegionScriptDef@@SIPAVCDefClassBase@@XZ=@AllocRegion@0")
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?RegisterDefs@CScriptInfoManager@@IAEXXZ")
int main()
{
    static char other[8], self[0x20], zero[0x20]; for (int i = 0; i < 4; ++i) {
        g_current = i & 1 ? other : g_manager; Function(self); EXPECT("CScriptDef Script CCutsceneDef Cutscene CRegionScriptDef Region "); CHECK(g_strings == 0 && !memcmp(self, zero, sizeof self));
    }
    printf(g_fails ? "00f2a0f0_TEST FAIL\n" : "00f2a0f0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
