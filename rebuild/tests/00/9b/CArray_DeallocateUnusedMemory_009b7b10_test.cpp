// Behaviour test for 0x009B7B10, CArray<pair<unsigned long, unsigned long> >::DeallocateUnusedMemory: the spare room goes, the pairs stay; the insertion of a range in every place and with every room. Runs the row's object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(const void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned int g_random = 1;
static int Random(int n) { g_random = g_random * 1103515245u + 12345u; return (int)((g_random >> 12) % (unsigned int)n); }
static char g_heap[0x40000]; static unsigned int g_top; static int g_on, g_mallocs, g_frees, g_refuse;      // the heap of the function: every block filled, every block given back once; g_refuse: how many requests go through before one is refused (-1: none)
extern "C" void* __cdecl malloc(unsigned int size) { if (g_on && g_refuse >= 0 && g_refuse-- == 0) return 0; char* p = g_heap + g_top + 8; g_top += (size + 23) & ~7u; if (g_top > sizeof g_heap) exit(3); *(unsigned int*)(p - 8) = 0x600D; *(unsigned int*)(p - 4) = size; memset(p, 0x5B, size + 8); if (g_on) ++g_mallocs; return p; }
extern "C" void __cdecl free(void* p) { if (!g_on || !p) return; CHECK(((unsigned int*)p)[-2] == 0x600D); ((unsigned int*)p)[-2] = 0xDEAD; ++g_frees; }
static unsigned int SizeOf(const void* p) { return p && ((unsigned int*)p)[-2] == 0x600D ? ((unsigned int*)p)[-1] : 0; }      // the size of a block that is in use
static bool EndIsClean(const void* p) { return At<unsigned int>(p, SizeOf(p)) == 0x5B5B5B5B; }
void* __cdecl operator new(unsigned int size) { return malloc(size); }
void __cdecl operator delete(void* p) { free(p); }
static unsigned int g_bottom; static void FreshHeap() { if (!g_bottom) g_bottom = g_top + 0x4000; g_top = g_bottom; g_mallocs = g_frees = 0; g_refuse = -1; g_on = 1; }
static void HeapIsEmpty() { g_on = 0; CHECK(g_mallocs == g_frees); }
struct Vec { char* First; char* Last; char* End; };
// CArray<T> is a vector {first, last, end}. The stand-in of DeallocateMemory gives the block back and empties the array.
static int g_dropped; extern "C" void __fastcall DropMemory(Vec* v) { ++g_dropped; free(v->First); v->First = v->Last = v->End = 0; }
extern "C" void __fastcall Function(Vec* self); extern "C" void __fastcall Insert(Vec* self, void*, void* place, const void* first, const void* last, const void* tag);
template<class T> static void ArrayTest(T*)
{
    for (int turn = 0; turn < 4000; ++turn) {
        int size = Random(20), room = size + Random(3) * Random(12), i, n = Random(12), at = Random(size + 1); T key[40], more[12]; FreshHeap(); g_dropped = 0; T* c = room ? (T*)malloc(room * sizeof(T)) : 0; Vec v = { (char*)c, (char*)(c + size), (char*)(c + room) }; for (i = 0; i < size; ++i) c[i] = key[i] = (T)(Random(100000) * 7919);
        if (turn % 2) { Function(&v); int want = room > size ? size : room; CHECK(g_dropped == (room > size) && (room > size || v.First == (char*)c)); room = want; }        // the spare room goes, the items stay
        else {        // n items from elsewhere go in front of the place; the room becomes twice the size or size + n if they do not fit
            for (i = 0; i < n; ++i) more[i] = (T)(Random(100000) * 104729); Insert(&v, 0, c + at, more, more + n, 0); if (size + n > room) { room = size + (size > n ? size : n); CHECK(v.First != (char*)c || !c); } else CHECK(v.First == (char*)c); for (i = size - 1; i >= at; --i) key[i + n] = key[i]; for (i = 0; i < n; ++i) key[at + i] = more[i]; size += n;
        }
        T* d = (T*)v.First; CHECK(v.Last == (char*)(d + size) && v.End == (char*)(d + room) && SizeOf(d) == room * sizeof(T) && (!room || EndIsClean(d)) && g_mallocs == g_frees + (d != 0)); if (v.Last == (char*)(d + size)) for (i = 0; i < size; ++i) CHECK(d[i] == key[i]); free(d); HeapIsEmpty();
    }
}
namespace std { template<class A, class B> struct pair { A first; B second; }; typedef pair<unsigned long, unsigned long> Pair; template<class I, class O> O __fastcall copy(I first, I last, O result); template<> Pair* __fastcall copy(const Pair* first, const Pair* last, Pair* result) { while (first != last) *result++ = *first++; return result; } }
#pragma comment(linker, "/alternatename:@Function@4=?DeallocateUnusedMemory@?$CArray@U?$pair@KK@std@@@@QAEXXZ")
#pragma comment(linker, "/alternatename:@Insert@24=??$_M_range_insert@PBU?$pair@KK@std@@@?$vector@U?$pair@KK@std@@V?$allocator@U?$pair@KK@std@@@2@@std@@QAEXPAU?$pair@KK@1@PBU21@1ABUforward_iterator_tag@1@@Z")
#pragma comment(linker, "/alternatename:@Reserve@12=?reserve@?$vector@U?$pair@KK@std@@V?$allocator@U?$pair@KK@std@@@2@@std@@QAEXI@Z")
#pragma comment(linker, "/alternatename:@Empty@4=?DeallocateMemory@?$CArray@U?$pair@KK@std@@@@QAEXXZ")
extern "C" void __fastcall Reserve(Vec* self, void*, unsigned int room); extern "C" void __fastcall Empty(Vec* self);
int main()
{
    g_dropped = 0; for (int turn = 0; turn < 4000; ++turn) {        // the function by itself: DeallocateMemory stands in its object
        int size = Random(12), room = size + Random(5), i; __int64 key[12]; FreshHeap(); __int64* c = room ? (__int64*)malloc(8 * room) : 0; for (i = 0; i < size; ++i) c[i] = key[i] = (__int64)Random(100000) * 104729 * 65537;
        Vec v = { (char*)c, (char*)(c + size), (char*)(c + room) }; Function(&v); __int64* d = (__int64*)v.First;
        CHECK(v.Last == (char*)(d + size) && v.End == (char*)(d + size) && (room == size) == (d == c && g_mallocs == (c != 0)) && SizeOf(d) == 8 * (unsigned)size && (!d || EndIsClean(d)));
        if (g_fails) break;
        for (i = 0; i < size; ++i) CHECK(d[i] == key[i]);
        free(d); HeapIsEmpty();
    }
    for (int turn2 = 0; turn2 < 4000; ++turn2) {        // n pairs from elsewhere go in front of the place; the room becomes twice the size or size + n if they do not fit
        int size = Random(20), room = size + Random(3) * Random(12), i, n = Random(12), at = Random(size + 1); __int64 key[40], more[12]; FreshHeap(); __int64* c = room ? (__int64*)malloc(8 * room) : 0; Vec v = { (char*)c, (char*)(c + size), (char*)(c + room) };
        for (i = 0; i < size; ++i) c[i] = key[i] = (__int64)Random(100000) * 7919 * 65537; for (i = 0; i < n; ++i) more[i] = (__int64)Random(100000) * 104729 * 65537;
        Insert(&v, 0, c + at, more, more + n, 0); if (size + n > room) { room = size + (size > n ? size : n); CHECK(v.First != (char*)c || !c); } else CHECK(v.First == (char*)c);
        for (i = size - 1; i >= at; --i) key[i + n] = key[i]; for (i = 0; i < n; ++i) key[at + i] = more[i]; size += n; __int64* d = (__int64*)v.First;
        CHECK(v.Last == (char*)(d + size) && v.End == (char*)(d + room) && SizeOf(d) == 8 * (unsigned)room && (!room || EndIsClean(d)) && g_mallocs == g_frees + (d != 0));
        if (v.Last == (char*)(d + size)) for (i = 0; i < size; ++i) CHECK(d[i] == key[i]);
        free(d); HeapIsEmpty(); if (g_fails) break;
    }
    for (int turn3 = 0; turn3 < 4000; ++turn3) {        // room for n pairs: a new block only if they do not fit; then the whole array is emptied
        int size = Random(12), room = size + Random(5), n = Random(20), i; __int64 key[12]; FreshHeap(); __int64* c = room ? (__int64*)malloc(8 * room) : 0; for (i = 0; i < size; ++i) c[i] = key[i] = (__int64)Random(100000) * 7919 * 65537;
        Vec v = { (char*)c, (char*)(c + size), (char*)(c + room) }; Reserve(&v, 0, n); __int64* d = (__int64*)v.First; if (n > room) { room = n; CHECK(d != c); } else CHECK(d == c);
        CHECK(v.Last == (char*)(d + size) && v.End == (char*)(d + room) && SizeOf(d) == 8 * (unsigned)room && (!room || EndIsClean(d)) && g_mallocs == g_frees + (d != 0)); if (g_fails) break;
        for (i = 0; i < size; ++i) CHECK(d[i] == key[i]);
        Empty(&v); CHECK(!v.First && !v.Last && !v.End && g_mallocs == g_frees); HeapIsEmpty(); if (g_fails) break;
    }
    printf(g_fails ? "009b7b10_TEST FAIL\n" : "009b7b10_TEST PASS\n");
    return g_fails ? 1 : 0;
}
