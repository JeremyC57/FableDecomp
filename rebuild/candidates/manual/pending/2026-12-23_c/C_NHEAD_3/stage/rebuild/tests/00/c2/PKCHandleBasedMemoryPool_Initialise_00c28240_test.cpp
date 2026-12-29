// Behaviour test for 0x00C28240: PKCHandleBasedMemoryPool::Initialise(size, memory flags)
// The old buffer goes first; the block is 16 bytes larger and used from the next 16-byte boundary; one free area takes it all; the flags stand at +0x30.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self, void*, unsigned long size, long flags);
#pragma comment(linker, "/alternatename:@Function@16=?Initialise@PKCHandleBasedMemoryPool@@QAEXKJ@Z")
static char g_pool[0x450]; static long g_memory[0x400]; static void* g_slots[8]; enum { NEXT = 0x14, PREV = 0x10, BEFORE = 0x18, AFTER = 0x1c };        // offsets in an area: free-list link, the link to it, the areas beside it
static void Empty() { memset(g_pool, 0, sizeof g_pool); memset(g_memory, 0, sizeof g_memory); }
static void*& List(int bucket) { return At<void*>(g_pool, 0x3c + 4 * bucket); }
static char* Area(int at, long size, int status) { char* a = (char*)g_memory + at; At<long>(a, 8) = size; At<char>(a, 0xe) = (char)status; return a; }
static void Link(int bucket, char* area) { At<void*>(area, NEXT) = List(bucket); if (List(bucket)) At<void*>(List(bucket), PREV) = area + NEXT; At<void*>(area, PREV) = &List(bucket); List(bucket) = area; }
static long g_block; static int g_area;
extern "C" void __fastcall Release(void* self) { CHECK(self == g_pool && !At<long>(g_pool, 0xc)); Log("release"); }
extern "C" void* __fastcall Alloc(unsigned long size) { CHECK(size == 0x12355); Log("alloc"); return (void*)g_block; }
extern "C" void* __fastcall Create(void* self, void*, void* address, unsigned long size, void* prev, void* next) { CHECK(self == g_pool && address == (void*)(g_block + 15 & ~15) && size == 0x12345 && !prev && !next); Log("create"); return &g_area; }
extern "C" void __fastcall Insert(void* self, void*, void* area) { CHECK(self == g_pool && area == &g_area); Log("insert"); }
#pragma comment(linker, "/alternatename:?ReleaseBuffer@PKCHandleBasedMemoryPool@@QAEXXZ=@Release@4")
#pragma comment(linker, "/alternatename:?PoolAlloc@@YIPAXK@Z=@Alloc@4")
#pragma comment(linker, "/alternatename:?CreateArea@PKCHandleBasedMemoryPool@@AAEPAVCHeader@1@PAXKPAV21@1@Z=@Create@24")
#pragma comment(linker, "/alternatename:?InsertFreeArea@PKCHandleBasedMemoryPool@@AAEXPAVCHeader@1@@Z=@Insert@12")
int main()
{
    for (g_block = 0x70000; g_block < 0x70010; ++g_block) { Empty(); Function(g_pool, 0, 0x12345, 0x77); EXPECT("release alloc create insert "); CHECK(At<long>(g_pool, 4) == (g_block + 15 & ~15) && At<long>(g_pool, 8) == g_block && At<long>(g_pool, 0xc) == 0x12345 && At<long>(g_pool, 0x30) == 0x77 && !At<long>(g_pool, 0x2c) && !At<long>(g_pool, 0x10)); }
    printf(g_fails ? "00c28240_TEST FAIL\n" : "00c28240_TEST PASS\n");
    return g_fails ? 1 : 0;
}
