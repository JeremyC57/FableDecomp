// Behaviour test for 0x00C286F0: PKCHandleBasedMemoryPool::GrowFreeArea(area)
// The neighbour behind goes first, then the one before; locked, not movable and without a place elsewhere; after the second way the merged area comes back.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??0exception@@QAE@ABV0@@Z=_Unused")
#pragma comment(linker, "/alternatename:??_Glength_error@std@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_Glogic_error@std@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?TestIfAreaIsGrowable@PKCHandleBasedMemoryPool@@AAEHPAVCHeader@1@J@Z=_Unused")
#pragma comment(linker, "/alternatename:__imp_??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@ABV01@@Z=_Unused")
#pragma comment(linker, "/alternatename:__imp_??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z=_Unused")
#pragma comment(linker, "/alternatename:__imp_??0exception@@QAE@ABV0@@Z=_Unused")
#pragma comment(linker, "/alternatename:__imp_??0exception@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:__imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:__imp_??1exception@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:__imp__memmove=_Unused")
extern "C" int __fastcall Function(void* self, void*, void** area);
#pragma comment(linker, "/alternatename:@Function@12=?GrowFreeArea@PKCHandleBasedMemoryPool@@AAEHAAPAVCHeader@1@@Z")
static char g_pool[0x450]; static long g_memory[0x400]; static void* g_slots[8]; enum { NEXT = 0x14, PREV = 0x10, BEFORE = 0x18, AFTER = 0x1c };        // offsets in an area: free-list link, the link to it, the areas beside it
static void Empty() { memset(g_pool, 0, sizeof g_pool); memset(g_memory, 0, sizeof g_memory); }
static void*& List(int bucket) { return At<void*>(g_pool, 0x3c + 4 * bucket); }
static char* Area(int at, long size, int status) { char* a = (char*)g_memory + at; At<long>(a, 8) = size; At<char>(a, 0xe) = (char)status; return a; }
static void Link(int bucket, char* area) { At<void*>(area, NEXT) = List(bucket); if (List(bucket)) At<void*>(List(bucket), PREV) = area + NEXT; At<void*>(area, PREV) = &List(bucket); List(bucket) = area; }
struct COwner { virtual void Move(void* resource, long handle, void* from, void* to, unsigned long size); virtual int CanMove(void* resource, long handle); };
static COwner g_owner; void COwner::Move(void*, long, void*, void*, unsigned long) { CHECK(0); }
static char *g_a[3], *g_place; static int g_can, g_found, g_merged;
int COwner::CanMove(void* resource, long handle) { CHECK((void*)this == (void*)g_pool && (long)resource == 0x9000 + handle); Log(handle == 2 ? "ask-next" : "ask-previous"); return g_can & handle ? 0x100 : 0; }
extern "C" void __fastcall Remove(void* self, void*, char* area) { CHECK(self == g_pool && area == g_a[1] && At<void*>(area, PREV)); List(0) = 0; At<void*>(area, PREV) = 0; area[0xe] = 0; Log("remove"); }
extern "C" void* __fastcall Find(void* self, void*, long size) { CHECK(self == g_pool && !At<void*>(g_a[1], PREV)); int side = size == 0x102 ? 2 : 1; CHECK(size == 0x100 + side); return g_found & side ? g_place : 0; }
extern "C" void __fastcall Move(void* self, void*, char* from, void* to) { CHECK(self == g_pool && to == g_place && g_a[1][0xe] == 'N'); Log(from == g_a[2] ? "move-next" : "move-previous"); }
extern "C" void* __fastcall Combine(void* self, void*, char* area) { CHECK(self == g_pool); Log(area == g_a[2] ? "combine-next" : "combine-previous"); return &g_merged; }
#pragma comment(linker, "/alternatename:?CombineAdjacentAreas@PKCHandleBasedMemoryPool@@AAEPAVCHeader@1@PAV21@@Z=@Combine@12")
#pragma comment(linker, "/alternatename:?MoveArea@PKCHandleBasedMemoryPool@@AAEXPAVCHeader@1@0@Z=@Move@16")
#pragma comment(linker, "/alternatename:?FindFreeArea@PKCHandleBasedMemoryPool@@AAEPAVCHeader@1@J@Z=@Find@12")
#pragma comment(linker, "/alternatename:?RemoveFreeArea@PKCHandleBasedMemoryPool@@AAEXPAVCHeader@1@@Z=@Remove@12")
static int Run(int there, int locked, int can, int found)
{
    Empty(); At<void*>(g_pool, 0) = *(void**)&g_owner; for (int i = 0; i < 3; ++i) { g_a[i] = Area(0x200 * i, 0x100 + (i == 2 ? 2 : 1), 'T'); int h = i == 2 ? 2 : 1; At<long>(g_a[i], 4) = h; At<long>(g_a[i], 0) = 0x9000 + h; g_a[i][0xf] = (locked & h) != 0; } g_place = Area(0x800, 0x200, 'N');
    g_a[1][0xe] = 'N'; At<long>(g_a[1], 8) = 0x40; Link(0, g_a[1]); At<void*>(g_a[1], AFTER) = there & 2 ? g_a[2] : 0; At<void*>(g_a[1], BEFORE) = there & 1 ? g_a[0] : 0; g_can = can; g_found = found; void* area = g_a[1]; int result = Function(g_pool, 0, &area);
    CHECK(area == g_a[1] || area == &g_merged); CHECK(List(0) == g_a[1] && g_a[1][0xe] == 'N' && At<void*>(g_a[1], PREV) == &List(0)); return result * 2 + (area == &g_merged);
}
int main()
{
    CHECK(Run(0, 0, 3, 3) == 0); EXPECT(""); CHECK(Run(3, 3, 3, 3) == 0); EXPECT(""); CHECK(Run(3, 0, 0, 3) == 0); EXPECT("ask-next ask-previous "); CHECK(Run(3, 0, 3, 0) == 0); EXPECT("ask-next remove ask-previous remove ");
    CHECK(Run(3, 0, 3, 3) == 2); EXPECT("ask-next remove move-next combine-next "); CHECK(Run(3, 0, 3, 1) == 3); EXPECT("ask-next remove ask-previous remove move-previous combine-previous ");
    CHECK(Run(1, 0, 3, 3) == 3); EXPECT("ask-previous remove move-previous combine-previous "); CHECK(Run(3, 2, 3, 3) == 3); EXPECT("ask-previous remove move-previous combine-previous "); CHECK(Run(3, 1, 1, 3) == 0); EXPECT("ask-next "); CHECK(Run(2, 0, 2, 2) == 2); EXPECT("ask-next remove move-next combine-next ");
    printf(g_fails ? "00c286f0_TEST FAIL\n" : "00c286f0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
