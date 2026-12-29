// Behaviour test for 0x006594BB: CTCVillage::UpdateCrowds()
// A village with and without the events and the sound player, with and without a sound definition; each of the two crowd events happened or not, with and without a sound for it: the frame is stored and the sound played only when both are there.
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
static void* __fastcall GetInfo(void* base, void*, Text** name) { int k = base == g_base[1]; CHECK(base == g_base[k] && !strcmp((*name)->Chars, "CEntitySoundDef")); ++g_looked; return g_has[k] ? g_info[k] : 0; }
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

static char g_self[0x40], g_owner[0x80], g_events, g_player, g_pair[2], g_init[0x40]; static long g_map[4]; static int g_happened, g_sounds; static long g_frame;
extern "C" const void* __fastcall GetPair(const void* map, void* edx, Text** name) { int k = !strcmp((*name)->Chars, "CROWD_BOO"); CHECK(map == g_def[0] + 0x28 && (k || !strcmp((*name)->Chars, "CROWD_CHEER"))); return g_sounds >> k & 1 ? g_pair + k : 0; }
extern "C" bool __fastcall Happened(const void* events, void* edx, long type, long frame) { CHECK(events == &g_events && (type == 14 || type == 15) && frame == (type == 14 ? 70 : 80)); Log(type == 14 ? "cheer?" : "boo?"); return (g_happened >> (type - 14) & 1) != 0; }
extern "C" long __fastcall GetFrame() { return ++g_frame; }
extern "C" void* __fastcall MakeInit(void* p) { memset(p, 0x5A, 0x20); return p; }
extern "C" unsigned long __fastcall Play(void* player, void* edx, const void* pair, const long* init, long a, long b, long c) { CHECK(player == &g_player && (a & 0xff) == 1 && (b & 0xff) == 0 && (c & 0xff) == 0 && init[0] == 0x5A5A5A5A); Log(pair == g_pair ? "cheer!" : pair == g_pair + 1 ? "boo!" : "??"); return 0; }
#pragma comment(linker, "/alternatename:?GetPSoundPair@CSoundMap@@QBEPBVCSoundPair@@ABVCCharString@@@Z=@GetPair@12")
#pragma comment(linker, "/alternatename:?HasEventOfTypeCreatedAfterFrame@CTCEntityEvents@@QBE_NW4EEventType@NEntityEvents@@J@Z=@Happened@16")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@GetFrame@0")
#pragma comment(linker, "/alternatename:??0CSoundInit@@QAE@XZ=@MakeInit@4")
#pragma comment(linker, "/alternatename:?PlayAttachedSample@CTCSoundPlayer@@QAEKABVCSoundPair@@ABVCSoundInit@@_N22@Z=@Play@28")
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?UpdateCrowds@CTCVillage@@AAEXXZ")
int main()
{
    g_map[0] = 0x10; g_map[1] = (long)&g_player; g_map[2] = 0x42; g_map[3] = (long)&g_events; At<void*>(g_self, 4) = g_owner; At<void*>(g_owner, 0x44) = g_map; At<void*>(g_owner, 0x48) = g_map + 4;
    for (int k = 0; k < 256; ++k) {
        bool events = (k & 1) != 0, player = (k & 2) != 0, has = (k & 4) != 0; int count = k >> 3 & 1; g_happened = k >> 4 & 3; g_sounds = k >> 6; bool on = events && player && has, cheer = on && (g_happened & g_sounds & 1), boo = on && (g_happened & g_sounds & 2);
        SetLookup(has, count); At<void*>(g_owner, 0x70) = g_base[0]; memset(g_owner + 0x20, 0, 0x24); if (player) At<long>(g_owner, 0x20) |= 1 << 0x10; if (events) At<long>(g_owner, 0x28) |= 4; At<long>(g_self, 0x20) = 70; At<long>(g_self, 0x24) = 80; g_frame = 500;
        Function(g_self); char want[90]; sprintf(want, "%s%s%s%s%s", on ? "cheer? " : "", cheer ? "cheer! " : "", on ? "boo? " : "", boo ? "boo! " : "", on && !count ? "def-gone " : ""); EXPECT(want); LOOKED(events && player, count);
        CHECK(At<long>(g_self, 0x20) == (cheer ? 501 : 70)); CHECK(At<long>(g_self, 0x24) == (boo ? 501 + cheer : 80));
    }
    printf(g_fails ? "006594bb_TEST FAIL\n" : "006594bb_TEST PASS\n");
    return g_fails ? 1 : 0;
}
