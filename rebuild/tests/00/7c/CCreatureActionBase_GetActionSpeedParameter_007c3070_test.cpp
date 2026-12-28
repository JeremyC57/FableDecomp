// Behaviour test for 0x007C3070: CTCDrainLife::GetSoulEffect() -- the number of the effect "SOUL_EFFECT" from the special effects of the definition
// No special effects, an effect or none under that name, and whoever owns the special effects last. The strings and the owner are given back; GetSubDef is the object's own copy.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" long __fastcall Function(void* drain);
#pragma comment(linker, "/alternatename:@Function@4=?GetSoulEffect@CTCDrainLife@@QBEJXZ")
struct Def { void** Table; long Count; }; static Def g_effects; static char g_def[0x20], g_drain[0x10], g_manager[4]; static void* g_defTable[16]; static void* g_effectsTable[3]; static long g_index = 321, g_number; static bool g_has, g_found; static int g_strings;
extern "C" void* __fastcall String(const char** string, void*, const char* text, long length) { ++g_strings; CHECK(length == -1); string[0] = text; Log(text); return string; }
extern "C" void __fastcall StringGone(const char** string) { --g_strings; Log("~"); Log(string[0]); }
static long* __fastcall FindSubDef(void* def, void*, const char** name) { Log("find"); CHECK(def == g_def && !strcmp(name[0], "CSpecialEffectsDef")); return g_has ? &g_index : 0; }
extern "C" void* __fastcall GetPDef(void* manager, void*, Def** result, long index) { Log("def"); CHECK(manager == g_manager && index == 321); ++g_effects.Count; *result = &g_effects; return result; }
extern "C" bool __fastcall GetEffect(void* effects, void*, const char** name, long* number) { Log("effect"); CHECK(effects == &g_effects && !strcmp(name[0], "SOUL_EFFECT") && *number == 0 && g_effects.Count > 0); if (g_found) *number = g_number; return g_found; }
static void __fastcall Gone(void* effects) { Log("gone"); CHECK(effects == &g_effects && g_effects.Count == 0); }
static void __fastcall Wrong(void*) { CHECK(false); }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@String@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringGone@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetPDef@16")
#pragma comment(linker, "/alternatename:?GetEffectFromString@CSpecialEffectsDef@@QBE_NABVCCharString@@AAJ@Z=@GetEffect@16")
int main()
{
    for (int i = 0; i < 16; ++i) g_defTable[i] = (void*)Wrong; g_defTable[14] = (void*)FindSubDef; g_effectsTable[0] = g_effectsTable[2] = (void*)Wrong; g_effectsTable[1] = (void*)Gone;
    At<void*>(g_def, 0) = g_defTable; At<void*>(g_def, 0x1C) = g_manager; At<void*>(g_drain, 0xC) = g_def; g_effects.Table = g_effectsTable;
    for (int k = 0; k < 8; ++k) for (g_number = -2; g_number < 900; g_number += 300) {
        g_has = (k & 1) != 0; g_found = (k & 2) != 0; long owners = k & 4 ? 2 : 0; g_effects.Count = owners;
        CHECK(Function(g_drain) == (g_has && g_found ? g_number : 0)); CHECK(g_effects.Count == owners && g_strings == 0);
        EXPECT(!g_has ? "SOUL_EFFECT CSpecialEffectsDef find ~ CSpecialEffectsDef ~ SOUL_EFFECT " : owners ? "SOUL_EFFECT CSpecialEffectsDef find ~ CSpecialEffectsDef def effect ~ SOUL_EFFECT "
            : "SOUL_EFFECT CSpecialEffectsDef find ~ CSpecialEffectsDef def effect ~ SOUL_EFFECT gone ");
    }
    printf(g_fails ? "007c3070_TEST FAIL\n" : "007c3070_TEST PASS\n");
    return g_fails ? 1 : 0;
}
