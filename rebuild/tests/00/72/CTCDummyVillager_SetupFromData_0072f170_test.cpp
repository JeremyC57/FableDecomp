// Behaviour test for 0x0072F170: CTCDummyVillager::SetupFromData(type, home, work, respawnable) -- keeps the data; a villager who comes back does so after a waiting time drawn between the two limits of the creature definition
// Respawnable or not, with and without a creature definition, equal and different limits, many seeds; every other byte of the object stays.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingBuilding@@@@UAEPAXI@Z=_Unused")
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

extern "C" void __fastcall Function(void* self, void* edx, unsigned long type, void* home, void* work, bool respawnable);
#pragma comment(linker, "/alternatename:@Function@24=?SetupFromData@CTCDummyVillager@@QAEXKPAVCThingBuilding@@0_N@Z")
static long g_number; static const bool g_noBase = false; static char g_self[0x60], g_world[0x20], g_time[0x20], g_home[4], g_work[4]; static unsigned long g_seed;
extern "C" void** __fastcall GetConstDefinition(void* manager, void*, void** result, long index) { CHECK(manager == g_manager && index == g_number); *result = g_noBase ? 0 : g_base[0]; if (!g_noBase) ++At<long>(g_base[0], 4); return result; }
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@GetConstDefinition@16")

#pragma pack(push, 1)
struct Pointer { void* Table; void* Item; };
#pragma pack(pop)
static int g_pointers;
extern "C" void* __fastcall MakePointer(Pointer* p) { p->Item = 0; ++g_pointers; return p; }
extern "C" void __fastcall FreePointer(Pointer* p) { p->Item = 0; --g_pointers; }
extern "C" void __fastcall SetItem(Pointer* p, void*, void* item) { p->Item = item; }
extern "C" void* __fastcall GetItem(const Pointer* p) { return p->Item; }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@MakePointer@4")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@FreePointer@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")

extern "C" void* __fastcall GetManager(const void* self) { CHECK(self == g_self); return g_manager; }
extern "C" void* __fastcall GetWorld(const void* self) { CHECK(self == g_self); return g_world; }
extern "C" unsigned long* __fastcall GetSeed(const void* self) { CHECK(self == g_self); Log("seed"); return &g_seed; }
extern "C" unsigned long __fastcall Turn(unsigned long value) { return value >> 13 | value << 19; }
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@GetManager@4")
#pragma comment(linker, "/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=@GetWorld@4")
#pragma comment(linker, "/alternatename:?GetPWorldSeed@CTCBase@@IBEPAKXZ=@GetSeed@4")
#pragma comment(linker, "/alternatename:?GFROR13@@YIJK@Z=@Turn@4")
int main()
{
    At<void*>(g_world, 0x1C) = g_time;
    for (int k = 0; k < 16; ++k) for (long span = 0; span < 9; span += 4) for (int s = 0; s < 40; ++s) {
        bool comes = k & 1, has = (k & 2) != 0, lastBase = (k & 8) != 0; int count = k >> 2 & 1; SetLookup(has, count); if (lastBase) At<long>(g_base[0], 4) = 0; g_number = 900 + s; At<long>(g_time, 0x14) = 70 + k; At<long>(g_def[0], 0xB8) = 3; At<long>(g_def[0], 0xBC) = 3 + span; g_seed = s * 7919 + 1; memset(g_self, 0x5A, sizeof g_self); At<void*>(g_self, 0x14) = At<void*>(g_self, 0x24) = 0;
        char want[sizeof g_self]; memcpy(want, g_self, sizeof want); At<long>(want, 0xC) = g_number; At<void*>(want, 0x14) = g_home; At<void*>(want, 0x24) = g_work; unsigned long r = g_seed * 0x24A1 + 0x24DF; r = r >> 13 | r << 19; At<long>(want, 0x40) = !comes ? 0x7FFFFFFF : has ? 3 + (span ? r % span : 0) + 70 + k : 71 + k;
        Function(g_self, 0, g_number, g_home, g_work, comes); char log[60]; sprintf(log, "%s%s%s", comes && has ? "seed " : "", comes && has && !count ? "def-gone " : "", comes && lastBase ? "base-gone " : ""); EXPECT(log); CHECK(!memcmp(want, g_self, sizeof want) && g_pointers == 0); if (lastBase) At<long>(g_base[0], 4) += 3; LOOKED(comes ? 1 : 0, count);
    }
    printf(g_fails ? "0072f170_TEST FAIL\n" : "0072f170_TEST PASS\n");
    return g_fails ? 1 : 0;
}
