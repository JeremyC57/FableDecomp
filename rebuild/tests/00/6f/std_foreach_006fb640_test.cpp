// Behaviour test for 0x006FB640, std::for_each over animation events: those from the start time up to the end time go to the end of the small vector, which grows by one each; its resize keeps the events that fit. Runs the row's object.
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
struct Event { int Id; float Time; }; struct List { Event* First; int Count; }; struct Filter { float Start, End; List* To; };
void* __cdecl operator new[](unsigned int size) { return malloc(size); } void __cdecl operator delete[](void* p) { free(p); }
extern "C" Filter* __fastcall Function(Filter* result, const Event* first, const Event* last, Filter filter); extern "C" void __fastcall Resize(List* self, void*, int count, const Event* value);
#pragma comment(linker, "/alternatename:@Function@24=??$for_each@PBVCEvent@NAnimationEvents@@VCGetEventsFilteredByTime@2@@std@@YI?AVCGetEventsFilteredByTime@NAnimationEvents@@PBVCEvent@2@0V12@@Z")
#pragma comment(linker, "/alternatename:@Resize@16=?resize@?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@QAEXJABVCEvent@NAnimationEvents@@@Z")
static void Fill(List* l, Event* key, int n) { l->Count = n; l->First = n ? (Event*)malloc(8 * n) : 0; for (int i = 0; i < n; ++i) { key[i].Id = Random(100000); key[i].Time = (float)Random(100); l->First[i] = key[i]; } }
int main()
{
    for (int turn = 0; turn < 3000; ++turn) {
        FreshHeap(); List list; Event key[40], event[12]; int had = Random(6), n = Random(12), i, count = had; Fill(&list, key, had); Filter f = { (float)Random(8), (float)Random(10), &list }, result;
        for (i = 0; i < n; ++i) { event[i].Id = Random(100000); event[i].Time = (float)Random(10); if (event[i].Time >= f.Start && event[i].Time < f.End) key[count++] = event[i]; }
        CHECK(Function(&result, event, event + n, f) == &result && !memcmp(&result, &f, sizeof f)); CHECK(list.Count == count && SizeOf(list.First) == 8u * count && (!count || !memcmp(list.First, key, 8 * count) && EndIsClean(list.First))); free(list.First); HeapIsEmpty();
    }
    for (int turn2 = 0; turn2 < 3000; ++turn2) {
        FreshHeap(); List list; Event key[40]; int had = Random(12), n = Random(14) - 1, i; Fill(&list, key, had); Event value = { Random(100000), 7.5f }; for (i = had; i < n; ++i) key[i] = value; Resize(&list, 0, n, &value); if (n < 0) n = 0;
        CHECK(list.Count == n && SizeOf(list.First) == 8u * n && (!n ? !list.First : !memcmp(list.First, key, 8 * n) && EndIsClean(list.First))); free(list.First); HeapIsEmpty();
    }
    printf(g_fails ? "006fb640_TEST FAIL\n" : "006fb640_TEST PASS\n");
    return g_fails ? 1 : 0;
}
