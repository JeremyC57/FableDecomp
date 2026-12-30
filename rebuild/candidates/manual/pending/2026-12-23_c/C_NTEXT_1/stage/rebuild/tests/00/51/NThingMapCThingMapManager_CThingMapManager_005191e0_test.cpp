// Behaviour test for 0x005191E0: NThingMap::CThingMapManager::CThingMapManager() -- the base, the class table, no numbers, an empty list of maps and an empty set of active maps
// Every word of the object; the head of the set is one block of 20 bytes that names itself on both sides.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static void Litter(unsigned int size) { void* block[16]; int i; for (i = 0; i < 16; ++i) memset(block[i] = malloc(size), 0xA5, size); for (i = 0; i < 16; ++i) free(block[i]); }      // so that a new block is not all zero by chance
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??1CThingMapManager@NThingMap@@UAE@XZ=_Unused")
extern "C" void* __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=??0CThingMapManager@NThingMap@@QAE@XZ")
static long g_manager[12];
extern "C" void* __fastcall Base(void* self) { CHECK(self == g_manager); g_manager[0] = 1; Log("base"); return self; }
#pragma comment(linker, "/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=@Base@4")
int main()
{
    char* const level = Here();
    memset(g_manager, 0x5A, sizeof g_manager); Litter(20); CHECK((Dirty(), Function(g_manager)) == g_manager); EXPECT("base "); CHECK(g_manager[0] != 1); const long* head = (const long*)g_manager[8]; CHECK(head && _msize((void*)head) == 20 && !(head[0] & 0xFF) && head[1] == 0 && head[2] == (long)head && head[3] == (long)head);
    for (int i = 1; i < 12; ++i) CHECK(g_manager[i] == (i == 1 || i > 9 ? 0x5A5A5A5A : i == 8 ? (long)head : 0));
    CHECK(Here() == level);
    printf(g_fails ? "005191e0_TEST FAIL\n" : "005191e0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
