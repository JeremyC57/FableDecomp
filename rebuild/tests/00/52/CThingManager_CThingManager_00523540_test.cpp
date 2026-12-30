// Behaviour test for 0x00523540: CThingManager::CThingManager(..) -- the class factory for 16 types, the parts of the world, empty lists, unique ids from 1, a draw distance of 60
// Every byte of the object that the constructor writes; three empty maps with heads of 0x20, 0x28 and 0x20 bytes; the order of the calls.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static void Litter(unsigned int size) { void* block[16]; int i; for (i = 0; i < 16; ++i) memset(block[i] = malloc(size), 0xA5, size); for (i = 0; i < 16; ++i) free(block[i]); }      // so that a new block is not all zero by chance
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CThingManager@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:?AddNewClassType@CClassFactory@@MAEXABVCClassTypeInit@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnCreateClass@CThingManager@@MAEXAAVCClass@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnDeleteClass@CThingManager@@MAEXAAVCClass@@@Z=_Unused")
extern "C" void* __fastcall Function(void* self, void*, const void* component, const void* definitions, void* world, void* players, void* navigators, unsigned long* seed, unsigned long, unsigned long, unsigned long);
#pragma comment(linker, "/alternatename:@Function@44=??0CThingManager@@QAE@ABVCMainGameComponent@@ABVCGameDefinitionManager@@AAVCWorld@@AAVCPlayerManager@@AAVCNavigatorManager@@PAKKKK@Z")
static unsigned char g_manager[0x100], g_model[0x100]; static void* g_table[16]; static struct { void** table; long word[5]; void* environment; } g_world; static long g_map, g_environment;
static void __stdcall Wrong() { CHECK(!"wrong slot"); }
static void* __fastcall WorldMap(const void* self) { CHECK(self == &g_world); Log("map"); return &g_map; }
extern "C" void* __fastcall Factory(void* self, void*, unsigned char types) { CHECK(self == g_manager && types == 16); At<long>(g_manager, 0) = 1; Log("factory"); return self; }
extern "C" void* __fastcall Name(void* self) { CHECK(self == g_manager + 0xE0); At<long>(self, 0) = 0x1234; Log("name"); return self; }
extern "C" void __fastcall Current(void* manager) { CHECK(manager == g_manager); Log("current"); }
extern "C" void __fastcall Types(void* self) { CHECK(self == g_manager && At<long>(g_manager, 0x7C) == 60); Log("types"); }
#pragma comment(linker, "/alternatename:??0CClassFactory@@IAE@E@Z=@Factory@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@Name@4")
#pragma comment(linker, "/alternatename:?SetCurrentThingManager@CThing@@SIXAAVCThingManager@@@Z=@Current@4")
#pragma comment(linker, "/alternatename:?InitThingTypes@CThingManager@@QAEXXZ=@Types@4")
int main()
{
    char* const level = Here();
    long component, definitions, players, navigators; unsigned long seed; int i; for (i = 0; i < 16; ++i) g_table[i] = (void*)Wrong; g_table[12] = (void*)WorldMap; g_world.table = g_table; g_world.environment = &g_environment;
    memset(g_manager, 0x5A, sizeof g_manager); Litter(0x20); Litter(0x28); Dirty(); CHECK(Function(g_manager, 0, &component, &definitions, &g_world, &players, &navigators, &seed, 1, 2, 3) == g_manager); EXPECT("factory map name current types ");
    memset(g_model, 0x5A, sizeof g_model); static const unsigned char zero[] = { 0x3C, 24, 0x54, 2, 0x5C, 4, 0x6C, 4, 0x70, 10, 0x84, 20, 0x98, 2, 0x9B, 2, 0xA0, 24, 0xBC, 4, 0xC8, 1, 0xD0, 4 }; for (i = 0; i < (int)sizeof zero; i += 2) memset(g_model + zero[i], 0, zero[i + 1]);
    void* parts[] = { &component, &definitions, &g_world, &g_map, &seed, &players, &navigators, &g_environment }; memcpy(g_model + 0x1C, parts, sizeof parts); At<long>(g_model, 0x68) = 1; At<long>(g_model, 0x7C) = 60; At<long>(g_model, 0x80) = 1; At<long>(g_model, 0xC4) = 2; At<long>(g_model, 0xE0) = 0x1234;
    CHECK(At<long>(g_manager, 0) != 1); At<long>(g_model, 0) = At<long>(g_manager, 0); static const int maps[] = { 0x58, 0x20, 0xB8, 0x28, 0xCC, 0x20 };
    for (i = 0; i < 6; i += 2) { long* head = At<long*>(g_manager, maps[i]); At<long*>(g_model, maps[i]) = head; CHECK(head && _msize(head) == (unsigned int)maps[i + 1] && !(head[0] & 0xFF) && !head[1] && head[2] == (long)head && head[3] == (long)head); }
    for (i = 0; i < 0x100; ++i) if (g_manager[i] != g_model[i]) { printf("byte +%x\n", i); ++g_fails; }
    CHECK(Here() == level);
    printf(g_fails ? "00523540_TEST FAIL\n" : "00523540_TEST PASS\n");
    return g_fails ? 1 : 0;
}
