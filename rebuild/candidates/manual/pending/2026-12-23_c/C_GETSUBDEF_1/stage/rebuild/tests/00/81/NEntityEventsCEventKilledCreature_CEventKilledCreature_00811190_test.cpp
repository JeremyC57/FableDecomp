// Behaviour test for 0x00811190: NEntityEvents::CEventKilledCreature::CEventKilledCreature(killer, killed) -- keeps the creature group of the killed thing, 0 when it is no creature
// With and without a creature definition, with and without other holders of it.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??_GCEventBase@NEntityEvents@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_GCEventKilledCreature@NEntityEvents@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetLifeTime@CEventBase@NEntityEvents@@UBEJXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetType@CEventKilledCreature@NEntityEvents@@UBE?AW4EEventType@2@XZ=_Unused")
#pragma comment(linker, "/alternatename:?IsReadyToDie@CEventBase@NEntityEvents@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnAdd@CEventBase@NEntityEvents@@UAEXABVCTCEntityEvents@@@Z=_Unused")
static void* g_baseTable[32]; static void* g_defTable[8]; static void* g_manager[2]; static long g_info[2][2] = { { 0x1234, -1 }, { 0x1235, -1 } };
static char g_base[2][0x40], g_def[2][0x120]; static bool g_has[2]; static int g_strings, g_looked;
struct Text { const char* Chars; unsigned long Length; };
extern "C" void* __fastcall MakeString(Text** self, void*, const char* text, long length) { CHECK(length == -1); Text* t = new Text; t->Chars = text; t->Length = strlen(text); *self = t; ++g_strings; return self; }
extern "C" void __fastcall FreeString(Text** self) { CHECK(*self != 0); delete *self; *self = 0; --g_strings; }
static void* __fastcall GetInfo(void* base, void*, Text** name) { int k = base == g_base[1]; CHECK(base == g_base[k] && !strcmp((*name)->Chars, "CCreatureDef")); ++g_looked; return g_has[k] ? g_info[k] : 0; }
extern "C" void** __fastcall GetDefinition(void* manager, void*, void** result, long index) { int k = index - 0x1234; CHECK(manager == g_manager && (k == 0 || k == 1)); *result = g_def[k]; ++At<long>(g_def[k], 4); return result; }
static void __fastcall DeleteDefinition(void* d) { Log(d == g_def[0] ? "def-gone" : d == g_def[1] ? "def2-gone" : "base-gone"); }
static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
static void SetLookup(bool has, long count)            // count: what others hold of the creature's definition; 0 = the row's own handle is the last
{
    int i; for (i = 0; i < 32; ++i) g_baseTable[i] = (void*)Wrong; for (i = 0; i < 8; ++i) g_defTable[i] = (void*)Wrong;
    g_baseTable[1] = g_defTable[1] = (void*)DeleteDefinition; g_baseTable[14] = (void*)GetInfo; memset(g_base, 0, sizeof g_base); memset(g_def, 0, sizeof g_def); g_looked = 0;
    for (i = 0; i < 2; ++i) { At<void*>(g_base[i], 0) = g_baseTable; At<long>(g_base[i], 4) = 3; At<void*>(g_base[i], 0x1C) = g_manager; At<void*>(g_def[i], 0) = g_defTable; At<long>(g_def[i], 4) = count; g_has[i] = has; }
}
#define LOOKED(times, count) CHECK(g_looked == (times) && g_strings == 0 && At<long>(g_def[0], 4) == (count) && At<long>(g_base[0], 4) == 3 && At<long>(g_base[1], 4) == 3)
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetDefinition@16")

extern "C" void* __fastcall Function(void* self, void* edx, const void* killer, const void* killed);
#pragma comment(linker, "/alternatename:@Function@16=??0CEventKilledCreature@NEntityEvents@@QAE@ABVCThing@@0@Z")
int main()
{
    char killer[0x80], killed[0x80]; long event[4];
    for (int k = 0; k < 8; ++k) {
        bool has = k & 1; int count = k >> 1 & 1; unsigned long group = k & 4 ? 0x80000 : 7; SetLookup(has, count); memset(g_def[0] + 8, 0x5A, 0x118); At<unsigned long>(g_def[0], 0xAC) = group; At<void*>(killer, 0x70) = g_base[1]; At<void*>(killed, 0x70) = g_base[0]; memset(event, 0x5A, sizeof event);
        CHECK(Function(event, 0, killer, killed) == event); EXPECT(has && !count ? "def-gone " : ""); LOOKED(1, count); CHECK(event[0] != 0x5A5A5A5A && event[1] == 0 && (unsigned long)event[2] == (has ? group : 0) && event[3] == 0x5A5A5A5A);
    }
    printf(g_fails ? "00811190_TEST FAIL\n" : "00811190_TEST PASS\n");
    return g_fails ? 1 : 0;
}
