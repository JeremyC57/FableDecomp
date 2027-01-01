// Behaviour test for 0x008F2280, CTCTavernGameCardBase::CardsMoving collects cards with vector<CCard*>::insert(place, first, last): a range from elsewhere in every place and with every room. Runs the row's object.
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
extern "C" void __cdecl NeverCalled() { printf("a function ran that no path of this test reaches\n"); exit(2); }       // class table entries and the like: the names only have to exist
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?SetState@CTCTavernGame@@QAEXW4ETavernGameStates@1@@Z=_NeverCalled")
extern "C" void __fastcall Insert(Vec* self, void*, int* place, int* first, int* last, const void* tag);
#pragma comment(linker, "/alternatename:@Insert@24=??$_M_range_insert@PAPAVCCard@@@?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@std@@QAEXPAPAVCCard@@00ABUforward_iterator_tag@1@@Z")
int main()
{
    for (int turn = 0; turn < 8000; ++turn) {        // the room becomes twice the size or size + n if the cards do not fit
        int size = Random(20), room = size + Random(3) * Random(12), i, n = Random(12), at = Random(size + 1), key[40], more[13]; FreshHeap(); int* c = room ? (int*)malloc(4 * room) : 0; Vec v = { (char*)c, (char*)(c + size), (char*)(c + room) };
        for (i = 0; i < size; ++i) c[i] = key[i] = Random(100000); for (i = 0; i < n; ++i) more[i] = Random(100000) + 200000; more[n] = -1;
        Insert(&v, 0, c + at, more, more + n, 0); if (size + n > room) { room = size + (size > n ? size : n); CHECK(v.First != (char*)c || !c); } else CHECK(v.First == (char*)c);
        for (i = size - 1; i >= at; --i) key[i + n] = key[i]; for (i = 0; i < n; ++i) key[at + i] = more[i]; size += n; int* d = (int*)v.First;
        CHECK(v.Last == (char*)(d + size) && v.End == (char*)(d + room) && SizeOf(d) == 4u * room && (!room || EndIsClean(d)) && g_mallocs == g_frees + (d != 0));
        if (v.Last == (char*)(d + size)) for (i = 0; i < size; ++i) CHECK(d[i] == key[i]);
        free(d); HeapIsEmpty(); if (g_fails) break;
    }
    printf(g_fails ? "008f2280_TEST FAIL\n" : "008f2280_TEST PASS\n");
    return g_fails ? 1 : 0;
}
