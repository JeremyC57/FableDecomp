// Behaviour test for 0x00C28870: PKCHandleBasedMemoryPool::PartialDefragment(size)
// Four free areas in three buckets: which are asked and grown, in which order, the limit at +0x2c, the list of areas that were tried, the new largest size; and a call that throws.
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
#pragma comment(linker, "/alternatename:__imp_??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@ABV01@@Z=_Unused")
#pragma comment(linker, "/alternatename:__imp_??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z=_Unused")
#pragma comment(linker, "/alternatename:__imp_??0exception@@QAE@ABV0@@Z=_Unused")
#pragma comment(linker, "/alternatename:__imp_??0exception@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:__imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:__imp_??1exception@@UAE@XZ=_Unused")
extern "C" int __fastcall Function(void* self, void*, long size);
#pragma comment(linker, "/alternatename:@Function@12=?PartialDefragment@PKCHandleBasedMemoryPool@@QAEHJ@Z")
static char g_pool[0x450]; static long g_memory[0x400]; static void* g_slots[8]; enum { NEXT = 0x14, PREV = 0x10, BEFORE = 0x18, AFTER = 0x1c };        // offsets in an area: free-list link, the link to it, the areas beside it
static void Empty() { memset(g_pool, 0, sizeof g_pool); memset(g_memory, 0, sizeof g_memory); }
static void*& List(int bucket) { return At<void*>(g_pool, 0x3c + 4 * bucket); }
static char* Area(int at, long size, int status) { char* a = (char*)g_memory + at; At<long>(a, 8) = size; At<char>(a, 0xe) = (char)status; return a; }
static void Link(int bucket, char* area) { At<void*>(area, NEXT) = List(bucket); if (List(bucket)) At<void*>(List(bucket), PREV) = area + NEXT; At<void*>(area, PREV) = &List(bucket); List(bucket) = area; }
struct COwner { virtual void Move(void* resource, long handle, void* from, void* to, unsigned long size); virtual int CanMove(void* resource, long handle); };
static COwner g_owner; void COwner::Move(void*, long, void*, void*, unsigned long) { CHECK(0); }
int COwner::CanMove(void*, long) { return 1; }
extern "C" { static int s_unused; void* g_memmove = (void*)memmove; }
// Four free areas of 0xC00, 0x880, 0x800 and 0x300 bytes, each with a taken area behind it. grows[i]: how often a step of 0x200 bytes is to be had for area i.
static long g_first = 0xC00, g_required = 0x1000, g_step = 0x200; static int BucketOf(long size) { return size >> 9 < 255 ? size >> 9 : 255; }
static int g_grows[4], g_can, g_tested, g_throw, g_new, g_freed; static char *g_areas[4], *g_place; static void* g_block;
static char* Beside(int i) { return (char*)g_memory + 0x400 + 0x40 * i; }
static int IndexOf(void* area) { int i = (int)((char*)area - (char*)g_memory) / 0x100; CHECK(i >= 0 && i < 4 && area == g_areas[i]); return i; }
static void Out(char* area) { char* next = (char*)At<void*>(area, NEXT); if (next) At<void*>(next, PREV) = At<void*>(area, PREV); *(void**)At<void*>(area, PREV) = next; }
void* __cdecl operator new(unsigned int size) { ++g_new; return malloc(size); }
void __cdecl operator delete(void* block) throw() { if (block) ++g_freed; free(block); }
extern "C" int __fastcall Test(void* self, void*, void* area, long required) { CHECK(self == g_pool && required == g_required); int i = IndexOf(area); ++g_tested; Log(i == 0 ? "test0" : i == 1 ? "test1" : i == 2 ? "test2" : "test3"); if (g_tested == g_throw) throw 5; return g_can >> i & 1; }
extern "C" void __fastcall Remove(void* self, void*, char* area) { CHECK(self == g_pool); IndexOf(area); Out(area); g_place = area; }
extern "C" void* __fastcall Find(void* self, void*, long size) { int i = IndexOf(g_place); CHECK(self == g_pool && size == 0x700 + i); Log(g_grows[i] ? "grow" : "no"); if (!g_grows[i]) return 0; --g_grows[i]; return Beside(8); }
extern "C" void __fastcall Move(void* self, void*, char* from, void* to) { CHECK(self == g_pool && from == Beside(IndexOf(g_place)) && to == Beside(8)); }
extern "C" void* __fastcall Combine(void* self, void*, char* beside) { char* area = g_place; CHECK(self == g_pool && beside == Beside(IndexOf(area))); Out(area); long size = At<long>(area, 8) += g_step; Link(BucketOf(size), area); if (At<long>(g_pool, 0x1c) < size) At<long>(g_pool, 0x1c) = size; return area; }
#pragma comment(linker, "/alternatename:?TestIfAreaIsGrowable@PKCHandleBasedMemoryPool@@AAEHPAVCHeader@1@J@Z=@Test@16")
#pragma comment(linker, "/alternatename:?RemoveFreeArea@PKCHandleBasedMemoryPool@@AAEXPAVCHeader@1@@Z=@Remove@12")
#pragma comment(linker, "/alternatename:?FindFreeArea@PKCHandleBasedMemoryPool@@AAEPAVCHeader@1@J@Z=@Find@12")
#pragma comment(linker, "/alternatename:?MoveArea@PKCHandleBasedMemoryPool@@AAEXPAVCHeader@1@0@Z=@Move@16")
#pragma comment(linker, "/alternatename:?CombineAdjacentAreas@PKCHandleBasedMemoryPool@@AAEPAVCHeader@1@PAV21@@Z=@Combine@12")
#pragma comment(linker, "/alternatename:__imp__memmove=_g_memmove")
static int Run(int can, int g0, int g1, int g2, int g3, int most, int fault)
{
    long sizes[4] = { g_first, 0x880, 0x800, 0x300 }; Empty(); At<long>(g_pool, 0x43c) = 1; At<void*>(g_pool, 0) = *(void**)&g_owner; At<long>(g_pool, 0x1c) = g_first; At<long>(g_pool, 0x2c) = most; g_can = can; g_grows[0] = g0; g_grows[1] = g1; g_grows[2] = g2; g_grows[3] = g3; g_tested = g_new = g_freed = 0; g_throw = fault;
    for (int i = 3; i >= 0; --i) { g_areas[i] = Area(0x100 * i, sizes[i], 'N'); At<void*>(g_areas[i], AFTER) = Beside(i); At<long>(Beside(i), 8) = 0x700 + i; Link(BucketOf(sizes[i]), g_areas[i]); }
    int result = -5; try { result = Function(g_pool, 0, g_required); } catch (int value) { result = value; } CHECK(g_new == g_freed); return result;
}
int main()
{
    CHECK(Run(1, 2, 0, 0, 0, 16, 0) == 1); EXPECT("test0 grow grow "); CHECK(At<long>(g_pool, 0x1c) == 0x1000 && g_new == 0);                       // the largest area grows far enough
    CHECK(Run(0, 0, 0, 0, 0, 16, 0) == 0); EXPECT("test0 test0 test1 test2 test3 "); CHECK(At<long>(g_pool, 0x1c) == 0xC00);                          // all are asked, from the largest bucket down
    CHECK(Run(0, 0, 0, 0, 0, 3, 0) == 0); EXPECT("test0 test0 test1 test2 "); CHECK(Run(0, 0, 0, 0, 0, 0, 0) == 0); EXPECT("test0 ");                // no more than the number at +0x2c
    CHECK(Run(4, 0, 0, 4, 0, 16, 0) == 1); EXPECT("test0 test0 test1 test2 grow grow grow grow "); CHECK(At<long>(g_pool, 0x1c) == 0x1000 && g_new == 0);
    CHECK(Run(8, 0, 0, 0, 1, 16, 0) == 0); EXPECT("test0 test0 test1 test2 test3 grow no "); CHECK(At<long>(g_pool, 0x1c) == 0xC00 && g_new == 1);  // one step only: the area is noted
    CHECK(Run(6, 0, 1, 1, 0, 16, 0) == 0); EXPECT("test0 test0 test1 grow no test2 grow no test3 "); CHECK(g_new == 2 && At<long>(g_pool, 0x1c) == 0xC00);
    CHECK(Run(1, 0, 0, 0, 0, 16, 0) == 0); EXPECT("test0 no test0 no test1 test2 test3 ");
    g_first = 0x1000; CHECK(Run(1, 0, 0, 0, 0, 16, 0) == 1); EXPECT("test0 "); CHECK(At<long>(g_pool, 0x1c) == 0x1000);                                // large enough already
    g_first = 0x20000; g_required = 0x21000; CHECK(Run(0, 0, 0, 0, 0, 16, 0) == 0); EXPECT("test0 test0 test1 test2 test3 "); CHECK(At<long>(g_pool, 0x1c) == 0x20000); g_first = 0xC00; g_required = 0x1000;      // the last list
    g_step = 0x40; CHECK(Run(8, 0, 0, 0, 1, 16, 0) == 0); EXPECT("test0 test0 test1 test2 test3 grow no "); CHECK(g_new == 1); g_step = 0x200;      // the grown area stays in its list and is not asked again
    CHECK(Run(2, 0, 1, 0, 0, 16, 4) == 5); EXPECT("test0 test0 test1 grow no test2 "); CHECK(g_new == 1 && g_freed == 1);                              // a call that throws: the unwind function gives the list of tried areas back
    printf(g_fails ? "00c28870_TEST FAIL\n" : "00c28870_TEST PASS\n");
    return g_fails ? 1 : 0;
}
