// Behaviour test for 0x00C28400: PKCHandleBasedMemoryPool::Defragment()
// A locked pool is left alone. Free areas go, taken ones move down in order with their bytes, handles and locks; padding is given back; the rest becomes one free area when it is larger than a header.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?Defragment@PKCHandleBasedMemoryPool@@QAEXXZ")
static char g_pool[0x450]; static long g_memory[0x400]; static void* g_slots[8]; enum { NEXT = 0x14, PREV = 0x10, BEFORE = 0x18, AFTER = 0x1c };        // offsets in an area: free-list link, the link to it, the areas beside it
static void Empty() { memset(g_pool, 0, sizeof g_pool); memset(g_memory, 0, sizeof g_memory); }
static void*& List(int bucket) { return At<void*>(g_pool, 0x3c + 4 * bucket); }
static char* Area(int at, long size, int status) { char* a = (char*)g_memory + at; At<long>(a, 8) = size; At<char>(a, 0xe) = (char)status; return a; }
static void Link(int bucket, char* area) { At<void*>(area, NEXT) = List(bucket); if (List(bucket)) At<void*>(List(bucket), PREV) = area + NEXT; At<void*>(area, PREV) = &List(bucket); List(bucket) = area; }
struct COwner { virtual void Move(void* resource, long handle, void* from, void* to, unsigned long size); virtual int CanMove(void* resource, long handle); };
int COwner::CanMove(void*, long) { CHECK(0); return 0; } static COwner g_owner; static int g_new, g_moves; static char *g_last, *g_tail; static long g_rest;
void COwner::Move(void* resource, long handle, void* from, void* to, unsigned long size) { CHECK((void*)this == (void*)g_pool && (long)resource == 0x9000 + handle && !g_slots[handle] && size == 0x40); CHECK(*(char*)from == 'a' + handle); memmove(to, from, size); ++g_moves; }
extern "C" void __fastcall Clear(void* self) { CHECK(self == g_pool); Log("clear"); }
extern "C" void* __fastcall Create(void* self, void*, void* address, unsigned long size, void* prev, void* next) { CHECK(self == g_pool && address == g_tail && size == (unsigned long)g_rest && prev == g_last && !next); Log("create"); return &g_new; }
extern "C" void __fastcall Insert(void* self, void*, void* area) { CHECK(self == g_pool && area == &g_new); Log("insert"); }
#pragma comment(linker, "/alternatename:?ClearFreeLists@PKCHandleBasedMemoryPool@@AAEXXZ=@Clear@4")
#pragma comment(linker, "/alternatename:?CreateArea@PKCHandleBasedMemoryPool@@AAEPAVCHeader@1@PAXKPAV21@1@Z=@Create@24")
#pragma comment(linker, "/alternatename:?InsertFreeArea@PKCHandleBasedMemoryPool@@AAEXPAVCHeader@1@@Z=@Insert@12")
static void Fill(long poolSize)                                        // free 0x20, taken 0, taken 1 (padding 8, locked), free 0x20, taken 2
{
    Empty(); memset(g_slots, 0x5A, sizeof g_slots); At<void*>(g_pool, 0) = *(void**)&g_owner; At<void*>(g_pool, 4) = g_memory; At<long>(g_pool, 0xc) = poolSize; At<void*>(g_pool, 0x440) = g_slots; g_moves = 0;
    static const int at[5] = { 0, 0x40, 0xA0, 0x108, 0x148 }; for (int i = 0; i < 5; ++i) { bool taken = i % 3 != 0; char* a = Area(at[i], taken ? 0x40 : 0x20, taken ? 'T' : 'N'); int h = i == 4 ? 2 : i - 1; if (taken) { At<long>(a, 4) = h; At<long>(a, 0) = 0x9000 + h; memset(a + 0x20, 'a' + h, 0x40); g_slots[h] = a; } else At<void*>(a, PREV) = &List(0); if (i == 2) { At<short>(a, 0xc) = 8; a[0xf] = 1; } At<void*>(a, AFTER) = i < 4 ? (char*)g_memory + at[i + 1] : 0; At<void*>(a, BEFORE) = i ? (char*)g_memory + at[i - 1] : 0; }
    g_tail = (char*)g_memory + 3 * 0x60; g_last = g_tail - 0x60; g_rest = poolSize - 3 * 0x60;
}
int main()
{
    Fill(0x400); At<long>(g_pool, 0x18) = 1; Function(g_pool); EXPECT(""); CHECK(!g_moves && !At<long>(g_pool, 0x10));
    for (int k = 0; k < 3; ++k) {
        Fill(k == 0 ? 0x400 : k == 1 ? 0x141 : 0x140); Function(g_pool); EXPECT(k < 2 ? "clear create insert " : "clear "); CHECK(g_moves == 3 && At<long>(g_pool, 0x10) == 0x120);
        for (int h = 0; h < 3; ++h) { char* a = (char*)g_memory + 0x60 * h; CHECK(g_slots[h] == a && At<long>(a, 0) == 0x9000 + h && At<long>(a, 4) == h && At<long>(a, 8) == 0x40 && At<short>(a, 0xc) == 0 && a[0xe] == 'T' && a[0xf] == (h == 1) && !At<void*>(a, PREV) && !At<void*>(a, NEXT) && At<void*>(a, BEFORE) == (h ? a - 0x60 : 0) && At<void*>(a, AFTER) == (h < 2 ? a + 0x60 : 0)); for (int i = 0; i < 0x40; ++i) CHECK(a[0x20 + i] == 'a' + h); }
    }
    Fill(0x400); char* a = Area(0, 0x40, 'T'); At<void*>(a, PREV) = 0; At<void*>(a, AFTER) = 0; g_slots[0] = a; g_tail = a + 0x60; g_last = 0; g_rest = 0x3A0; Function(g_pool); EXPECT("clear create insert "); CHECK(!g_moves && g_slots[0] == a && At<long>(g_pool, 0x10) == 0x60);      // an area at its place stays; as in Fable.exe the new free area does not get it as its neighbour
    printf(g_fails ? "00c28400_TEST FAIL\n" : "00c28400_TEST PASS\n");
    return g_fails ? 1 : 0;
}
