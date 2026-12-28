// Behaviour test for 0x0076C9A0: CTCEnemy::OnSerialise(context) -- the two flags, and the faction by its name: saved only when it is not that of the definition, looked up again on loading
// All modes of the context, with and without a faction, a definition and a difference; an empty and a real name are loaded; other holders or none.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??$Transfer@VCCharString@@@CPersistContext@@QAEXPBDAAVCCharString@@ABV1@@Z=_Unused")
#pragma comment(linker, "/alternatename:??$Transfer@_N@CPersistContext@@QAEXPBDAA_NAB_N@Z=_Unused")
static void* g_baseTable[32]; static void* g_defTable[8]; static void* g_manager[2]; static long g_info[2][2] = { { 0x1234, -1 }, { 0x1235, -1 } };
static char g_base[2][0x40], g_def[2][0x120]; static bool g_has[2]; static int g_strings, g_looked;
struct Text { const char* Chars; unsigned long Length; };
extern "C" void* __fastcall MakeString(Text** self, void*, const char* text, long length) { CHECK(length == -1); Text* t = new Text; t->Chars = text; t->Length = strlen(text); *self = t; ++g_strings; return self; }
extern "C" void __fastcall FreeString(Text** self) { CHECK(*self != 0); delete *self; *self = 0; --g_strings; }
static void* __fastcall GetInfo(void* base, void*, Text** name) { int k = base == g_base[1]; CHECK(base == g_base[k] && !strcmp((*name)->Chars, "CEnemyDef")); ++g_looked; return g_has[k] ? g_info[k] : 0; }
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

extern "C" void __fastcall Function(void* self, void* edx, void* context, bool flag);
#pragma comment(linker, "/alternatename:@Function@16=?OnSerialise@CTCEnemy@@MAEXAAVCPersistContext@@_N@Z")
static char g_self[0x24], g_thing[0xC0], g_context[0x20], g_found[4]; static Text g_factionText = { "Wasps", 5 }; static Text* g_faction = &g_factionText; static bool g_differs; static const char* g_loaded; static char g_kept[20];
static long g_number; static bool g_known = true;
extern "C" void* __fastcall GetManager(const void* self) { CHECK(self == g_self); return g_manager; }
extern "C" void** __fastcall GetConstDefinition(void* manager, void*, void** result, long index) { CHECK(manager == g_manager && index == g_number); *result = g_known ? g_base[0] : 0; if (g_known) ++At<long>(g_base[0], 4); return result; }
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@GetManager@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@GetConstDefinition@16")
static char g_world[0x60], g_factions[4]; extern "C" { char g_stringTable[4]; }
extern "C" void* __fastcall PeekWorld(const void* self) { CHECK(self == g_self); return g_world; }
#pragma comment(linker, "/alternatename:?PeekWorld@CTCBase@@IBEABVCWorld@@XZ=@PeekWorld@4")
class CCharString; class CPersistContext { public: template<class T> void Transfer(const char* name, T& value, const T& standard); };      // defined in C++: /alternatename does not bind these names
template<> void CPersistContext::Transfer<bool>(const char* name, bool& value, const bool& standard) { int i = (char*)&value - g_self; CHECK((char*)this == g_context && (i == 0xC || i == 0xD) && !strcmp(name, i == 0xC ? "FriendsWithEverythingFlag" : "EnableFollowersEnemyProxy") && standard == (i == 0xD)); Log(i == 0xC ? "friends" : "follow"); }
template<> void CPersistContext::Transfer<CCharString>(const char* name, CCharString& value, const CCharString& standard) { Text* t = *(Text**)&value; CHECK((char*)this == g_context && !strcmp(name, "FactionName") && !*(*(Text**)&standard)->Chars); Log("name"); strcpy(g_kept, t->Chars); if (g_loaded) t->Chars = g_loaded; }
extern "C" void* __fastcall EmptyString(Text** self) { return MakeString(self, 0, "", -1); }
extern "C" void* __fastcall CopyString(Text** self, void*, Text* const* other) { return MakeString(self, 0, (*other)->Chars, -1); }
extern "C" void* __fastcall AssignString(Text** self, void*, Text* const* other) { **self = **other; return self; }
extern "C" bool __fastcall StringDiffers(Text* const* self, void*, const char* text) { return strcmp((*self)->Chars, text) != 0; }
extern "C" bool __fastcall NameDiffers(const long* self, void*, Text* const* text) { CHECK(*self == 0x777 && !strcmp((*text)->Chars, "Wasps")); return g_differs; }
extern "C" long* __fastcall GetDefName(const void* manager, void*, long* result, long number) { CHECK(manager == g_manager && number == 0x4242); *result = 0x777; return result; }
extern "C" void* __fastcall GetFaction(const void* factions, void*, Text** name) { CHECK(factions == g_factions && !strcmp((*name)->Chars, "Bandits")); Log("faction"); return g_found; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@EmptyString@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyString@12")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@AssignString@12")
#pragma comment(linker, "/alternatename:??9CCharString@@QBE_NPBD@Z=@StringDiffers@12")
#pragma comment(linker, "/alternatename:??9CDefString@@QBE_NABVCCharString@@@Z=@NameDiffers@12")
#pragma comment(linker, "/alternatename:?GetDefNameFromGlobalIndex@CDefinitionManager@@QBE?AVCDefString@@J@Z=@GetDefName@16")
#pragma comment(linker, "/alternatename:?GetPFaction@CFactionManager@@QBEPAVCFaction@@ABVCCharString@@@Z=@GetFaction@12")
int main()
{
    At<void*>(g_world, 0x54) = g_factions;
    for (int k = 0; k < 320; ++k) {
        #define F(n) (((k >> (n)) & 1) != 0)
        bool has = F(0), lastBase = F(2), faction = F(3); int count = k >> 1 & 1, mode = k >> 6; bool saving = mode == 1 || mode == 3; g_differs = F(4); g_loaded = saving ? 0 : F(5) ? "Bandits" : ""; SetLookup(has, count); if (lastBase) At<long>(g_base[0], 4) = 0; g_number = 0x9000 + k; At<unsigned short>(g_thing, 0x8C) = (unsigned short)g_number; At<long>(g_def[0], 0x28) = 0x4242;
        memset(g_self, 0x5A, sizeof g_self); At<void*>(g_self, 4) = g_thing; At<void*>(g_self, 0x18) = faction ? &g_faction : 0; At<long>(g_context, 0x18) = mode; char after[sizeof g_self]; memcpy(after, g_self, sizeof after); bool asks = saving && faction, looks = !saving && *g_loaded; if (looks) At<void*>(after, 0x18) = g_found;
        char want[80]; sprintf(want, "friends follow name %s%s%s", looks ? "faction " : "", asks && has && !count ? "def-gone " : "", saving && lastBase ? "base-gone " : ""); Function(g_self, 0, g_context, F(5)); EXPECT(want); CHECK(!strcmp(g_kept, asks && has && g_differs ? "Wasps" : "") && !memcmp(after, g_self, sizeof after)); if (lastBase) At<long>(g_base[0], 4) = 3; LOOKED(asks ? 1 : 0, count);
    }
    printf(g_fails ? "0076c9a0_TEST FAIL\n" : "0076c9a0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
